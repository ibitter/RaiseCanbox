#include "config.h"  
#ifndef _PROTOCOL_H_
#define _PROTOCOL_H_

#include "config.h"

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
void main(void) {}  
