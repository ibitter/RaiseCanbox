typedef unsigned char u8;  
typedef unsigned int u16;  
typedef unsigned long u32;  
/**
 * stc8h.h — STC8H1K17  SFR 头文件（Keil C51 版）
 *
 * 仅包含本项目用到的寄存器。完整寄存器定义请从 STC-ISP 工具
 * "Keil仿真设置"页面导出官方 STC8H.h。
 */

#ifndef __STC8H_H__
#define __STC8H_H__

// ==================== 8051 标准寄存器 ====================
sfr ACC      = 0xE0;
sfr B        = 0xF0;
sfr PSW      = 0xD0;
sfr SP       = 0x81;
sfr DPL      = 0x82;
sfr DPH      = 0x83;
sfr PCON     = 0x87;
sfr TCON     = 0x88;
sfr TMOD     = 0x89;
sfr TL0      = 0x8A;
sfr TL1      = 0x8B;
sfr TH0      = 0x8C;
sfr TH1      = 0x8D;
sfr IE       = 0xA8;
sfr IP       = 0xB8;
sfr SCON     = 0x98;
sfr SBUF     = 0x99;

// ==================== 扩展寄存器 (STC8H系列) ====================

// ---- IO口数据寄存器 ----
sfr P0       = 0x80;
sfr P1       = 0x90;
sfr P2       = 0xA0;
sfr P3       = 0xB0;
sfr P4       = 0xC0;
sfr P5       = 0xC8;

// ---- IO口模式配置寄存器 ----
sfr P0M1     = 0x93;
sfr P0M0     = 0x94;
sfr P1M1     = 0x91;
sfr P1M0     = 0x92;
sfr P2M1     = 0x95;
sfr P2M0     = 0x96;
sfr P3M1     = 0xB1;
sfr P3M0     = 0xB2;
sfr P4M1     = 0xB3;
sfr P4M0     = 0xB4;
sfr P5M1     = 0xC9;
sfr P5M0     = 0xCA;

// ---- 辅助寄存器 ----
sfr AUXR     = 0x8E;
sfr AUXR1    = 0xA2;
sfr AUXR2    = 0x8F;
sfr INTCLKO  = 0x8F;   // STC8H 中断与时钟输出

// ---- 外部中断 ----
sfr INT_CLKO = 0x8F;

// ---- 定时器2 ----
sfr T2H      = 0xD6;
sfr T2L      = 0xD7;
sfr TH2      = 0xD6;       // STC8H别名 (兼容标准8052命名)
sfr TL2      = 0xD7;

// ---- 中断使能寄存器2 ----
sfr IE2      = 0xAF;
// 注意: IE2(0xAF) 不是标准位寻址SFR，Keil C51评估版不支持sbit
// 改用位操作宏
#define ET2_BIT  2
#define SET_ET2()  (IE2 |=  (1 << ET2_BIT))
#define CLR_ET2()  (IE2 &= ~(1 << ET2_BIT))
#define GET_ET2()  ((IE2 >> ET2_BIT) & 1)

// ---- 电源管理 ----
sfr P_SW1    = 0xA2;

// ==================== IO口位定义 ====================

// P0
sbit P00 = P0 ^ 0;
sbit P01 = P0 ^ 1;
sbit P02 = P0 ^ 2;
sbit P03 = P0 ^ 3;
sbit P04 = P0 ^ 4;
sbit P05 = P0 ^ 5;
sbit P06 = P0 ^ 6;
sbit P07 = P0 ^ 7;

// P1
sbit P10 = P1 ^ 0;
sbit P11 = P1 ^ 1;
sbit P12 = P1 ^ 2;
sbit P13 = P1 ^ 3;
sbit P14 = P1 ^ 4;
sbit P15 = P1 ^ 5;
sbit P16 = P1 ^ 6;
sbit P17 = P1 ^ 7;

// P3
sbit P30 = P3 ^ 0;
sbit P31 = P3 ^ 1;
sbit P32 = P3 ^ 2;
sbit P33 = P3 ^ 3;
sbit P34 = P3 ^ 4;
sbit P35 = P3 ^ 5;
sbit P36 = P3 ^ 6;
sbit P37 = P3 ^ 7;

// P5
sbit P50 = P5 ^ 0;
sbit P51 = P5 ^ 1;
sbit P52 = P5 ^ 2;
sbit P53 = P5 ^ 3;
sbit P54 = P5 ^ 4;
sbit P55 = P5 ^ 5;

// SCON 位定义
sbit SM0  = SCON ^ 7;
sbit SM1  = SCON ^ 6;
sbit SM2  = SCON ^ 5;
sbit REN  = SCON ^ 4;
sbit TB8  = SCON ^ 3;
sbit RB8  = SCON ^ 2;
sbit TI   = SCON ^ 1;
sbit RI   = SCON ^ 0;

// TCON 位定义
sbit TF1  = TCON ^ 7;
sbit TR1  = TCON ^ 6;
sbit TF0  = TCON ^ 5;
sbit TR0  = TCON ^ 4;
sbit IE1  = TCON ^ 3;
sbit IT1  = TCON ^ 2;
sbit IE0  = TCON ^ 1;
sbit IT0  = TCON ^ 0;

// IE 位定义
sbit EA   = IE ^ 7;
sbit ELVD = IE ^ 6;
sbit EADC = IE ^ 5;
sbit ES   = IE ^ 4;
sbit ET1  = IE ^ 3;
sbit EX1  = IE ^ 2;
sbit ET0  = IE ^ 1;
sbit EX0  = IE ^ 0;

// IP 位定义
sbit PPCA = IP ^ 7;
sbit PLVD = IP ^ 6;
sbit PADC = IP ^ 5;
sbit PS   = IP ^ 4;
sbit PT1  = IP ^ 3;
sbit PX1  = IP ^ 2;
sbit PT0  = IP ^ 1;
sbit PX0  = IP ^ 0;

// AUXR 位定义 (AUXR=0x8E 不是标准位寻址SFR, 用位运算代替)
// sbit T0x12 = AUXR ^ 7;   // Timer0 1T/12T选择
// sbit T1x12 = AUXR ^ 6;   // Timer1 1T/12T选择
// sbit T2_CT  = AUXR ^ 3;  // Timer2 计数/定时选择
// sbit T2x12  = AUXR ^ 2;  // Timer2 1T/12T选择 (STC8H: bit2)
// 代码中已直接使用位运算操作 AUXR

// ==================== 中断向量号 ====================
#define INT0_VECT   0   // 外部中断0
#define TIMER0_VECT 1   // 定时器0
#define INT1_VECT   2   // 外部中断1
#define TIMER1_VECT 3   // 定时器1
#define UART1_VECT  4   // 串口1
#define ADC_VECT    5   // ADC
#define LVD_VECT    6   // 低电压检测
#define PCA_VECT    7   // PCA
#define UART2_VECT  8   // 串口2
#define SPI_VECT    9   // SPI
#define INT2_VECT   10  // 外部中断2
#define INT3_VECT   11  // 外部中断3
#define TIMER2_VECT 12  // 定时器2

#endif // __STC8H_H__

// ================== MCU配置 ==================

// ================== 引脚定义 (不变) ==================
// TSSOP20 Pin13 (P3.4) = 软件UART_RX ← 接雷达模块TX
// TSSOP20 Pin14 (P3.5) = 软件UART_TX → 接雷达模块RX(可选)
// TSSOP20 Pin6  (P1.7)  = 软件串口TX → 接车机串口RX
// TSSOP20 Pin15 (P3.6)  = 状态LED
// TSSOP20 Pin1  (P1.2)  = 蜂鸣器(有源,高电平响)

// ================== UART配置 ==================

// ================== 0x2E协议常量 ==================

// ================== 定时参数 ==================

// ================== 数据类型 ==================
typedef unsigned char  u8;
typedef unsigned int   u16;
typedef unsigned long  u32;

typedef struct {
    u8  flags;          // Bit7=倒车, Bit6-0=探头数
    u16 distances[SENSOR_MAX]; // 探头距离, 0xFFFF=无效
} RadarData;

// ================== 全局变量 ==================
extern RadarData g_radar;
extern volatile u8 g_reverse;
extern volatile u16 g_tick10ms;



/**
 * 距离cm → 协议值 (1~11, 1=最远/安全, 11=最近/危险)
 * 返回0x00表示无效
 */
u8 Protocol_ScaleDistance(u16 distance_cm);

/**
 * 构建后雷达数据帧
 * buf 至少8字节: [2E 22 04 D0 D1 D2 D3 CK]
 * dist_cm 为4路距离(cm), 0xFFFF表示无效
 */
void Protocol_BuildRear(unsigned char *buf, unsigned int *dist_cm);

/**
 * 构建倒车状态帧
 * buf 至少5字节: [2E 24 01 ST CK]
 * reverse: 1=倒挡, 0=非倒挡
 */
void Protocol_BuildStatus(unsigned char *buf, unsigned char reverse);

/**
 * 计算校验和: 0xFF - sum(data[0..len-1])
 */
unsigned char Protocol_Checksum(unsigned char *data, unsigned char len);

/**
 * STC8H1K17 倒车雷达协议转换盒 — 睿志诚(0x2E)协议版
 *
 * 功能：
 *   软件UART接收雷达模块数据 (9600bps, AA...55协议)
 *   转换为0x2E协议帧发送给安卓车机 (38400bps)
 *   中值滤波 + 距离分级蜂鸣器报警
 *
 * 协议输出给安卓车机:
 *   0x2E 0x22 0x04 D0 D1 D2 D3 CKSUM  (后雷达, 50ms间隔)
 *   0x2E 0x24 0x01 ST CKSUM           (倒车状态, 变化时发送)
 *
 * 时钟：内部IRC 24MHz
 * 封装：TSSOP20
 */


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

// 上一次发送/蜂鸣器的tick值
static u16 lastSendTick = 0;
static u16 lastBuzzerTick = 0;
static u8  prev_reverse = 0;

// 蜂鸣器状态
static u8  buzzerState = 0;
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

// ================== 主函数 ==================
void main(void)
{
    u8 i;

    System_Init();

    // 初始化
    for (i = 0; i < SENSOR_MAX; i++) {
        g_radar.distances[i] = 0xFFFF;
        filterCnt[i] = 0;
        filterIdx[i] = 0;
    }
    g_radar.flags = 0;

    // LED闪烁3次表示启动完成
    for (i = 0; i < 3; i++) {
        volatile u32 d;
        PIN_LED = 0;
        for (d = 0; d < 200000; d++);
        PIN_LED = 1;
        for (d = 0; d < 200000; d++);
    }

    EA = 1;  // 全局中断使能

    // 主循环
    while (1)
    {
        u16 tick = g_tick10ms;

        // ── 每50ms发送一帧给车机 ──
        if ((u16)(tick - lastSendTick) >= (OUTPUT_INTERVAL_MS / 10)) {
            lastSendTick = tick;

            if (g_reverse) {
                SendToCar();     // 发送后雷达帧(0x22)
            }

            // 倒车状态变化 → 立即发送状态帧(0x24)
            if (g_reverse != prev_reverse) {
                u8 status_frame[PROTO_STAT_LEN];
                prev_reverse = g_reverse;
                Protocol_BuildStatus(status_frame, g_reverse);
                for (i = 0; i < PROTO_STAT_LEN; i++) {
                    SoftUART_SendByte(status_frame[i]);
                }
            }

            // LED指示: 倒车时常亮, 非倒车时灭
            PIN_LED = g_reverse ? 0 : 1;
        }

        // ── 蜂鸣器处理 (50ms粒度) ──
        if ((u16)(tick - lastBuzzerTick) >= (OUTPUT_INTERVAL_MS / 10)) {
            lastBuzzerTick = tick;
            BuzzerProcess();
        }

        // IDLE省电 (可选项)
        // PCON |= 0x01;
        // _nop_(); _nop_();
    }
}

// ================== 系统初始化 ==================
void System_Init(void)
{
    EA = 0;

    // GPIO配置 (TSSOP20封装)
    // Pin13 P3.4      = 雷达RX (准双向输入, 默认)
    // Pin14 P3.5      = 雷达TX (推挽, 可选)
    // Pin6  P1.7      = 车机串口TX (推挽)
    // Pin15 P3.6      = LED输出 (推挽)
    // Pin1  P1.2      = 蜂鸣器输出 (推挽)
    // 其他引脚默认准双向

    P3M1 = 0x00; P3M0 = 0x62;  // P3.5/雷达TX + P3.6/LED 推挽
    P5M1 = 0x00; P5M0 = 0x00;  // P5全部准双向
    P1M1 = 0x00; P1M0 = 0x84;  // P1.7/车机TX + P1.2/蜂鸣器 推挽

    // 初始电平
    PIN_CAR_TX = 1;    // 软件串口空闲高电平
    PIN_LED = 1;       // LED熄灭
    PIN_BUZZER = 0;    // 蜂鸣器静音
    PIN_RADAR_TX = 1;  // 雷达TX空闲

    // 初始化外设
    Timer2_Init_Radar();  // 软件UART接收雷达数据 (9600bps)
    Timer0_Init();

    prev_reverse = 0;
    buzzerState = 0;
    buzzerToggleCnt = 0;
}

// ================== 软件UART初始化 (Timer2, 接收雷达数据) ==================
// P3.4 (Pin13) 软件UART RX, 9600bps, 3x过采样
// Timer2 中断频率 = 9600 × 3 = 28800 Hz
// FOSC=24MHz, 12T模式: 机器周期=0.5μs
// 9600bps → 3x过采样 = 28800Hz
// 重载值 = 65536 - 24000000/12/28800 ≈ 65536 - 69 = 65467 (0xFFBB)

#define SWR_OVERSAMPLE  3
#define SWR_START_SAMP  4

static u8 swr_state;
static u8 swr_byte;
static u8 swr_bits;
static u8 swr_scnt;

void Timer2_Init_Radar(void)
{
    // T2_CT=0(定时器模式), UART_M0x6=0(UART/12分频)
    // T2x12保持默认0 → Timer2 = 12T模式
    AUXR &= ~0x28;
    TH2 = 0xFF;
    TL2 = 0xBB;            // 重载值 65467 ≈ 28800Hz
    SET_ET2();             // 使能Timer2中断
    AUXR |= 0x10;          // T2R=1 启动

    swr_state = 0;
}

// ================== Timer2中断 = 软件UART接收雷达帧 ==================
void Timer2_ISR(void) interrupt TIMER2_VECT
{
    u8 sample = PIN_RADAR_RX;

    switch (swr_state) {
    case 0:     // IDLE — 等待起始位下降沿
        if (sample == 0) {
            swr_state = 1;
            swr_scnt = 0;
        }
        break;

    case 1:     // START — 移位到数据位中点
        if (++swr_scnt >= SWR_START_SAMP) {
            swr_scnt = 0;
            swr_bits = 0;
            swr_byte = 0;
            swr_state = 2;
        }
        break;

    case 2:     // DATA — 采样8个数据位
        if (++swr_scnt >= SWR_OVERSAMPLE) {
            swr_scnt = 0;
            if (sample) swr_byte |= (u8)(1 << swr_bits);
            if (++swr_bits >= 8) {
                swr_state = 3;
            }
        }
        break;

    case 3:     // STOP — 确认停止位后存入缓冲
        if (++swr_scnt >= SWR_OVERSAMPLE) {
            swr_scnt = 0;
            rxBuf[rxPos++] = swr_byte;
            if (rxPos >= sizeof(rxBuf)) rxPos = 0;

            // ---- 帧解析 ----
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

// ================== 解析雷达帧 ==================
void ParseRadarFrame(unsigned char *buf, unsigned char len)
{
    // ─────────────────────────────────────────────────────────
    // 输入协议: AA...55 格式 (雷达模块 → STC8H)
    //
    // 格式A(8探头): AA 14 D1~D8 CK 55 → len=20
    // 格式B(带FLAGS): AA 15 F D1~D8 CK 55 → len=21
    // 格式C(6探头): AA 10 D1~D6 CK 55  → len=16
    // 格式D(4探头): AA 0C D1~D4 CK 55  → len=12
    //
    // 输出策略: 取后4路, 若输入<4路则全部输出
    // ─────────────────────────────────────────────────────────

    u8 offset, totalSensors, srcOffset;
    u8 outCount, i;

    if (len == 0x15) {
        if (buf[2] & 0x80) g_reverse = 1;
        totalSensors = (len - 5) / 2;
        offset = 3;          // 数据从buf[3]开始(跳过AA+LEN+FLAGS)
    } else {
        totalSensors = (len - 4) / 2;
        offset = 2;          // 数据从buf[2]开始(跳过AA+LEN)
    }

    if (totalSensors > SENSOR_MAX) totalSensors = SENSOR_MAX;

    outCount = (totalSensors >= 4) ? 4 : totalSensors;
    // 取后outCount路: 跳过前(totalSensors - outCount)路数据
    srcOffset = (totalSensors <= outCount) ? offset : (offset + (totalSensors - outCount) * 2);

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

// ================== 中值滤波 ==================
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

// ================== Timer0初始化 (10ms基准) ==================
void Timer0_Init(void)
{
    // 24MHz / 12 = 2MHz
    // 10ms = 20000个计数
    // 重载值 = 65536 - 20000 = 45536 (0xB1E0)

    TMOD &= 0xF0;
    TMOD |= 0x01;       // Timer0 16位模式
    TH0 = 0xB1;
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

// ================== 软件串口发送字节 (38400bps) ==================
// FOSC=24MHz, 12T模式: 机器周期=0.5μs
// 38400bps → 1bit ≈ 26μs ≈ 52个机器周期
// 延时循环校准值:
//   for(t=0; t<17; t++);  ≈ 26μs

void SoftUART_SendByte(u8 dat)
{
    u8 i;
    u8 t;

    // 起始位 (低)
    PIN_CAR_TX = 0;
    for (t = 0; t < 17; t++);

    // 8位数据 (LSB first)
    for (i = 0; i < 8; i++) {
        if (dat & 0x01)
            PIN_CAR_TX = 1;
        else
            PIN_CAR_TX = 0;
        dat >>= 1;
        for (t = 0; t < 17; t++);
    }

    // 停止位 (高)
    PIN_CAR_TX = 1;
    for (t = 0; t < 17; t++);
}

// ================== 发送数据帧给车机 (0x2E协议) ==================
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

// ================== 蜂鸣器处理 ==================
// 根据最近障碍物距离调整蜂鸣频率:
//   >150cm → 静音
//   100~150cm → 500ms周期 (慢嘀)
//   60~100cm  → 250ms周期
//   30~60cm   → 100ms周期 (快嘀)
//   <30cm     → 连续鸣叫
void BuzzerProcess(void)
{
    u8 i, n;
    u16 minDist = 0xFFFF;
    u8 toggleTicks = 0;  // 0=静音, 255=连续响

    if (!g_reverse) {
        PIN_BUZZER = 0;
        buzzerState = 0;
        buzzerToggleCnt = 0;
        return;
    }

    n = g_radar.flags & 0x3F;
    if (n == 0 || n > 4) n = 4;

    // 找最近有效距离
    for (i = 0; i < n; i++) {
        if (g_radar.distances[i] != 0xFFFF && g_radar.distances[i] < minDist) {
            minDist = g_radar.distances[i];
        }
    }

    // 根据距离确定蜂鸣周期 (单位: 50ms tick)
    if (minDist == 0xFFFF || minDist > 150) {
        // 无障碍或很远 → 静音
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
        toggleTicks = 1;   // 50ms响/50ms停 = 100ms周期 → 快嘀
    } else if (minDist <= 100) {
        toggleTicks = 2;   // 100ms响/100ms停 ≈ 200ms周期
    } else {
        toggleTicks = 5;   // 250ms响/250ms停 = 500ms周期 → 慢嘀
    }

    // 蜂鸣器翻转逻辑
    if (++buzzerToggleCnt >= toggleTicks) {
        buzzerToggleCnt = 0;
        PIN_BUZZER = !PIN_BUZZER;
    }
}
