#ifndef _ALL_IN_ONE_H_  
#define _ALL_IN_ONE_H_  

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

#endif  
