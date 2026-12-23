#ifndef _CONFIG_H_
#define _CONFIG_H_

// ================== MCU配置 ==================
#define FOSC            24000000UL  // 内部IRC 24MHz

// ================== 引脚定义 (不变) ==================
// TSSOP20 Pin2  (P1.3)  = 软件UART_RX ← 接雷达模块TX
#define PIN_RADAR_RX    P13
// TSSOP20 Pin14 (P3.5) = 软件UART_TX → 接雷达模块RX(可选)
#define PIN_RADAR_TX    P35
// TSSOP20 Pin6  (P1.7)  = 软件串口TX → 接车机串口RX
#define PIN_CAR_TX      P17
// TSSOP20 Pin15 (P3.6)  = 状态LED
#define PIN_LED         P36
// TSSOP20 Pin1  (P1.2)  = 蜂鸣器(有源,高电平响)
#define PIN_BUZZER      P12
// TSSOP20 Pin19 (P1.0)  = 电压检测 (ADC0)
#define PIN_VOLTAGE     ADC_CHS_ADC0

// ================== 电压检测参数 ==================
// ADC参考电压 (mV)
#define ADC_VREF_MV     3300UL
// 分压电阻: R1(上) + R2(下), 输出电压 = VIN * R2/(R1+R2)
#define VOLT_DIV_R1     33000UL     // 33KΩ
#define VOLT_DIV_R2     8200UL      // 8.2KΩ
// 计算系数: mV = adc * ADC_VREF_MV / 1024 * (R1+R2)/R2
// 预计算为整数运算: mV = adc * 系数 / 1024
#define VOLT_SCALE_MUL  (ADC_VREF_MV * (VOLT_DIV_R1 + VOLT_DIV_R2) / VOLT_DIV_R2)
// 分压后最大可测电压 (mV)
#define VOLT_MAX_MV     (ADC_VREF_MV * (VOLT_DIV_R1 + VOLT_DIV_R2) / VOLT_DIV_R2)
// ADC采样间隔 (主循环次数, 每50ms一次主循环 → 500ms = 10次)
#define VOLT_SAMPLE_INTERVAL  10

// ================== UART配置 ==================
#define RADAR_BAUD      9600        // 雷达模块输入波特率
#define CAR_BAUD        38400       // 输出至车机波特率 (0x2E协议)

// ================== 0x2E协议常量 ==================
#define PROTO_HEADER    0x2E        // 帧头
#define PROTO_FUNC_REAR 0x22        // 后雷达数据
#define PROTO_FUNC_STAT 0x24        // 倒车状态
#define PROTO_REAR_LEN  8           // 后雷达帧总长: 2E 22 04 D0 D1 D2 D3 CK
#define PROTO_STAT_LEN  5           // 状态帧总长:   2E 24 01 ST CK

// ================== 定时参数 ==================
#define OUTPUT_INTERVAL_MS  50      // 50ms发送一帧(20Hz)
#define FILTER_WINDOW       5       // 中值滤波窗口
#define SENSOR_MAX          8       // 最大探头数（自动识别4~8）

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

#endif
