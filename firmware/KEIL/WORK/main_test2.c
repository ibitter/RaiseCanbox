/**
 * STC8H1K17 倒车雷达协议转换�?�?睿志�?0x2E)协议�? *
 * 功能�? *   软件UART接收雷达模块数据 (9600bps, AA...55协议)
 *   转换�?x2E协议帧发送给安卓车机 (38400bps)
 *   中值滤�?+ 距离分级蜂鸣器报�? *
 * 协议输出给安卓车�?
 *   0x2E 0x22 0x04 D0 D1 D2 D3 CKSUM  (后雷�? 50ms间隔)
 *   0x2E 0x24 0x01 ST CKSUM           (倒车状�? 变化时发�?
 *
 * 时钟：内部IRC 24MHz
 * 封装：TSSOP20
 */

#include "stc8h.h"
#include "config.h"
#include "protocol.h"

// ================== 全局变量 ==================
RadarData g_radar;
volatile u8  g_reverse = 0;
volatile u16 g_tick10ms = 0;

// UART接收缓冲
static u8 rxBuf[32];
static u8 rxPos = 0;

// 滤波缓冲
static u16 filterBuf[SENSOR_MAX][FILTER_WINDOW];
static u8  filterIdx[SENSOR_MAX];
static u8  filterCnt[SENSOR_MAX];

// 上一次发�?蜂鸣器的tick�?static u16 lastSendTick = 0;
static u16 lastBuzzerTick = 0;
static u8  prev_reverse = 0;

// 蜂鸣器状�?static u8  buzzerState = 0;
static u8  buzzerToggleCnt = 0;

// ================== 函数声明 ==================
void System_Init(void);
void Timer2_Init_Radar(void);
void Timer0_Init(void);
void SoftUART_SendByte(u8 dat);
void SendToCar(void);
void BuzzerProcess(void);
void ParseRadarFrame(unsigned char *buf, unsigned char len);
u16  MedianFilter(u8 ch, u16 val);
unsigned char Protocol_Checksum(unsigned char *data, unsigned char len);
void Protocol_BuildRear(unsigned char *buf, unsigned int *dist_cm);
void Protocol_BuildStatus(unsigned char *buf, unsigned char reverse);

// ================== 主函�?==================
void NOT_main(void)
{
    u8 i;

    System_Init();

    // 初始�?    for (i = 0; i < SENSOR_MAX; i++) {
        g_radar.distances[i] = 0xFFFF;
        filterCnt[i] = 0;
        filterIdx[i] = 0;
    }
    g_radar.flags = 0;

    // LED闪烁3次表示启动完�?    for (i = 0; i < 3; i++) {
        volatile u32 d;
        PIN_LED = 0;
        for (d = 0; d < 200000; d++);
        PIN_LED = 1;
        for (d = 0; d < 200000; d++);
    }

    EA = 1;  // 全局中断使能

    // 主循�?    while (1)
    {
        u16 tick = g_tick10ms;

        // ── �?0ms发送一帧给车机 ──
        if ((u16)(tick - lastSendTick) >= (OUTPUT_INTERVAL_MS / 10)) {
            lastSendTick = tick;

            if (g_reverse) {
                SendToCar();     // 发送后雷达�?0x22)
            }

            // 倒车状态变�?�?立即发送状态帧(0x24)
            if (g_reverse != prev_reverse) {
                u8 status_frame[PROTO_STAT_LEN];
                prev_reverse = g_reverse;
                Protocol_BuildStatus(status_frame, g_reverse);
                for (i = 0; i < PROTO_STAT_LEN; i++) {
                    SoftUART_SendByte(status_frame[i]);
                }
            }

            // LED指示: 倒车时常�? 非倒车时灭
            PIN_LED = g_reverse ? 0 : 1;
        }

        // ── 蜂鸣器处�?(50ms粒度) ──
        if ((u16)(tick - lastBuzzerTick) >= (OUTPUT_INTERVAL_MS / 10)) {
            lastBuzzerTick = tick;
            BuzzerProcess();
        }

        // IDLE省电 (可选项)
        // PCON |= 0x01;
        // _nop_(); _nop_();
    }
}

// ================== 系统初始�?==================
void System_Init(void)
{
    EA = 0;

    // GPIO配置 (TSSOP20封装)
    // Pin13 P3.4      = 雷达RX (准双向输�? 默认)
    // Pin14 P3.5      = 雷达TX (推挽, 可�?
    // Pin6  P1.7      = 车机串口TX (推挽)
    // Pin15 P3.6      = LED输出 (推挽)
    // Pin1  P1.2      = 蜂鸣器输�?(推挽)
    // 其他引脚默认准双�?
    P3M1 = 0x00; P3M0 = 0x62;  // P3.5/雷达TX + P3.6/LED 推挽
    P5M1 = 0x00; P5M0 = 0x00;  // P5全部准双�?    P1M1 = 0x00; P1M0 = 0x84;  // P1.7/车机TX + P1.2/蜂鸣�?推挽

    // 初始电平
    PIN_CAR_TX = 1;    // 软件串口空闲高电�?    PIN_LED = 1;       // LED熄灭
    PIN_BUZZER = 0;    // 蜂鸣器静�?    PIN_RADAR_TX = 1;  // 雷达TX空闲

    // 初始化外�?    Timer2_Init_Radar();  // 软件UART接收雷达数据 (9600bps)
    Timer0_Init();

    prev_reverse = 0;
    buzzerState = 0;
    buzzerToggleCnt = 0;
}

// ================== 软件UART初始�?(Timer2, 接收雷达数据) ==================
// P3.4 (Pin13) 软件UART RX, 9600bps, 3x过采�?// Timer2 中断频率 = 9600 × 3 = 28800 Hz
// FOSC=24MHz, 12T模式: 机器周期=0.5μs
// 9600bps �?3x过采�?= 28800Hz
// 重载�?= 65536 - 24000000/12/28800 �?65536 - 69 = 65467 (0xFFBB)

#define SWR_OVERSAMPLE  3
#define SWR_START_SAMP  4

static u8 swr_state;
static u8 swr_byte;
static u8 swr_bits;
static u8 swr_scnt;

void Timer2_Init_Radar(void)
{
    // T2_CT=0(定时器模�?, UART_M0x6=0(UART/12分频)
    // T2x12保持默认0 �?Timer2 = 12T模式
    AUXR &= ~0x28;
    TH2 = 0xFF;
    TL2 = 0xBB;            // 重载�?65467 �?28800Hz
    SET_ET2();             // 使能Timer2中断
    AUXR |= 0x10;          // T2R=1 启动

    swr_state = 0;
}

// ================== Timer2中断 = 软件UART接收雷达�?==================
void Timer2_ISR(void) interrupt TIMER2_VECT
{
    u8 sample = PIN_RADAR_RX;

    switch (swr_state) {
    case 0:     // IDLE �?等待起始位下降沿
        if (sample == 0) {
            swr_state = 1;
            swr_scnt = 0;
        }
        break;

    case 1:     // START �?移位到数据位中点
        if (++swr_scnt >= SWR_START_SAMP) {
            swr_scnt = 0;
            swr_bits = 0;
            swr_byte = 0;
            swr_state = 2;
        }
        break;

    case 2:     // DATA �?采样8个数据位
        if (++swr_scnt >= SWR_OVERSAMPLE) {
            swr_scnt = 0;
            if (sample) swr_byte |= (u8)(1 << swr_bits);
            if (++swr_bits >= 8) {
                swr_state = 3;
            }
        }
        break;

    case 3:     // STOP �?确认停止位后存入缓冲
        if (++swr_scnt >= SWR_OVERSAMPLE) {
            swr_scnt = 0;
            rxBuf[rxPos++] = swr_byte;
            if (rxPos >= sizeof(rxBuf)) rxPos = 0;

            // ---- 帧解�?----
            if (rxPos == 1 && swr_byte != 0xAA) {
                rxPos = 0;
            } else if (rxPos >= 3) {
                u8 len = rxBuf[1];
                if (len < 6 || len > 23) {
                    rxPos = 0;
                } else if (rxPos >= len) {
                    if (rxBuf[len - 1] == 0x55) {
                        u8 ck = 0, j;
                        for (j = 1; j < len - 2; j++) ck ^= rxBuf[j];
                        if (ck == rxBuf[len - 2]) {
                            ParseRadarFrame(rxBuf, len);
                        }
                    }
                    rxPos = 0;
                }
            }

            swr_state = 0;
        }
        break;
    }
}

// ================== 解析雷达�?==================
void ParseRadarFrame(unsigned char *buf, unsigned char len)
{
    // ─────────────────────────────────────────────────────────
    // 输入协议: AA...55 格式 (雷达模块 �?STC8H)
    //
    // 格式A(8探头): AA 14 D1~D8 CK 55 �?len=20
    // 格式B(带FLAGS): AA 15 F D1~D8 CK 55 �?len=21
    // 格式C(6探头): AA 10 D1~D6 CK 55  �?len=16
    // 格式D(4探头): AA 0C D1~D4 CK 55  �?len=12
    //
    // 输出策略: 取后4�? 若输�?4路则全部输出
    // ─────────────────────────────────────────────────────────

    u8 offset, totalSensors, srcOffset;
    u8 outCount, i;

    if (len == 0x15) {
        if (buf[2] & 0x80) g_reverse = 1;
        totalSensors = (len - 5) / 2;
        offset = 3;          // 数据从buf[3]开�?跳过AA+LEN+FLAGS)
    } else {
        totalSensors = (len - 4) / 2;
        offset = 2;          // 数据从buf[2]开�?跳过AA+LEN)
    }

    if (totalSensors > SENSOR_MAX) totalSensors = SENSOR_MAX;

    outCount = (totalSensors >= 4) ? 4 : totalSensors;
    // 取后outCount�? 跳过�?totalSensors - outCount)路数�?    srcOffset = (totalSensors <= outCount) ? offset : (offset + (totalSensors - outCount) * 2);

    g_radar.flags = (g_reverse ? 0x80 : 0) | outCount;

    for (i = 0; i < outCount; i++) {
        u16 dist = ((u16)buf[srcOffset + i * 2] << 8) | buf[srcOffset + i * 2 + 1];

        if (dist == 0xFFFF || dist == 0xFFFE || dist > 400) {
            g_radar.distances[i] = 0xFFFF;
        } else {
            g_radar.distances[i] = MedianFilter(i, dist);
        }
    }

    // 倒车标记: FLAGS含倒车标志, 或其他格式由距离<150cm判断
    if (!(len == 0x15 && (buf[2] & 0x80))) {
        g_reverse = 0;
        for (i = 0; i < outCount; i++) {
            if (g_radar.distances[i] < 150) {
                g_reverse = 1;
                break;
            }
        }
    }
}

// ================== 中值滤�?==================
u16 MedianFilter(u8 ch, u16 val)
{
    u16 sorted[FILTER_WINDOW];
    u8 i, j, cnt;

    if (ch >= SENSOR_MAX) return val;

    filterBuf[ch][filterIdx[ch]] = val;
    filterIdx[ch] = (filterIdx[ch] + 1) % FILTER_WINDOW;
    if (filterCnt[ch] < FILTER_WINDOW) filterCnt[ch]++;

    cnt = filterCnt[ch];
    for (i = 0; i < cnt; i++) sorted[i] = filterBuf[ch][i];

    for (i = 0; i < cnt - 1; i++) {
        for (j = 0; j < cnt - 1 - i; j++) {
            if (sorted[j] > sorted[j + 1]) {
                u16 t = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = t;
            }
        }
    }
    return sorted[cnt / 2];
}

// ================== Timer0初始�?(10ms基准) ==================
void Timer0_Init(void)
{
    // 24MHz / 12 = 2MHz
    // 10ms = 20000个计�?    // 重载�?= 65536 - 20000 = 45536 (0xB1E0)

    TMOD &= 0xF0;
    TMOD |= 0x01;       // Timer0 16位模�?    TH0 = 0xB1;
    TL0 = 0xE0;
    ET0 = 1;
    TR0 = 1;
}

void Timer0_ISR(void) interrupt TIMER0_VECT
{
    TH0 = 0xB1;
    TL0 = 0xE0;
    g_tick10ms++;
}

// ================== 软件串口发送字�?(38400bps) ==================
// FOSC=24MHz, 12T模式: 机器周期=0.5μs
// 38400bps �?1bit �?26μs �?52个机器周�?// 延时循环校准�?
//   for(t=0; t<17; t++);  �?26μs

void SoftUART_SendByte(u8 dat)
{
    u8 i;
    u8 t;

    // 起始�?(�?
    PIN_CAR_TX = 0;
    for (t = 0; t < 17; t++);

    // 8位数�?(LSB first)
    for (i = 0; i < 8; i++) {
        if (dat & 0x01)
            PIN_CAR_TX = 1;
        else
            PIN_CAR_TX = 0;
        dat >>= 1;
        for (t = 0; t < 17; t++);
    }

    // 停止�?(�?
    PIN_CAR_TX = 1;
    for (t = 0; t < 17; t++);
}

// ================== 发送数据帧给车�?(0x2E协议) ==================
void SendToCar(void)
{
    u8 frame[PROTO_REAR_LEN];
    u8 i;
    u16 dist[4];

    for (i = 0; i < 4; i++) {
        dist[i] = g_radar.distances[i];
    }

    Protocol_BuildRear(frame, dist);

    for (i = 0; i < PROTO_REAR_LEN; i++) {
        SoftUART_SendByte(frame[i]);
    }
}

// ================== 蜂鸣器处�?==================
// 根据最近障碍物距离调整蜂鸣频率:
//   >150cm �?静音
//   100~150cm �?500ms周期 (慢嘀)
//   60~100cm  �?250ms周期
//   30~60cm   �?100ms周期 (快嘀)
//   <30cm     �?连续鸣叫
void BuzzerProcess(void)
{
    u8 i, n;
    u16 minDist = 0xFFFF;
    u8 toggleTicks = 0;  // 0=静音, 255=连续�?
    if (!g_reverse) {
        PIN_BUZZER = 0;
        buzzerState = 0;
        buzzerToggleCnt = 0;
        return;
    }

    n = g_radar.flags & 0x3F;
    if (n == 0 || n > 4) n = 4;

    // 找最近有效距�?    for (i = 0; i < n; i++) {
        if (g_radar.distances[i] != 0xFFFF && g_radar.distances[i] < minDist) {
            minDist = g_radar.distances[i];
        }
    }

    // 根据距离确定蜂鸣周期 (单位: 50ms tick)
    if (minDist == 0xFFFF || minDist > 150) {
        // 无障碍或很远 �?静音
        PIN_BUZZER = 0;
        buzzerToggleCnt = 0;
        return;
    }

    if (minDist <= 30) {
        // 连续鸣叫
        PIN_BUZZER = 1;
        return;
    }

    if (minDist <= 60) {
        toggleTicks = 1;   // 50ms�?50ms�?= 100ms周期 �?快嘀
    } else if (minDist <= 100) {
        toggleTicks = 2;   // 100ms�?100ms�?�?200ms周期
    } else {
        toggleTicks = 5;   // 250ms�?250ms�?= 500ms周期 �?慢嘀
    }

    // 蜂鸣器翻转逻辑
    if (++buzzerToggleCnt >= toggleTicks) {
        buzzerToggleCnt = 0;
        PIN_BUZZER = !PIN_BUZZER;
    }
}
