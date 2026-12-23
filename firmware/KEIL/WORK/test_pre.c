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
void Protocol_BuildRear();

/**
 * 构建倒车状态帧
 * buf 至少5字节: [2E 24 01 ST CK]
 * reverse: 1=倒挡, 0=非倒挡
 */
void Protocol_BuildStatus();

/**
 * 计算校验和: 0xFF - sum(data[0..len-1])
 */
unsigned char Protocol_Checksum();

--------  
