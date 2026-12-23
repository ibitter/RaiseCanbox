/**
 * protocol.c — 睿志诚(0x2E)协议封装
 *
 * 输出协议格式:
 *   0x2E func len [data...] checksum
 *   checksum = 0xFF - (func + len + data[0] + ... + data[n-1])
 */

#include "protocol.h"

unsigned char Protocol_Checksum(unsigned char *ptr, unsigned char len)
{
    u8 sum = 0;
    while (len--) sum += *ptr++;
    return 0xFF - sum;
}

u8 Protocol_ScaleDistance(u16 distance_cm)
{
    u8 val;

    if (distance_cm == 0xFFFF || distance_cm == 0xFFFE || distance_cm > 400)
        return 0x00;   // 无效

    if (distance_cm <= 30)
        return 11;     // 最近
    if (distance_cm >= 150)
        return 1;      // 安全/远

    // 线性映射: 30cm→11, 150cm→1
    // val = 11 - (d-30)*10 / 120
    val = 11 - (u8)((u16)(distance_cm - 30) * 10 / 120);
    if (val < 1)  val = 1;
    if (val > 11) val = 11;
    return val;
}

void Protocol_BuildRear(unsigned char *buf, unsigned int *dist_cm)
{
    u8 i;

    buf[0] = PROTO_HEADER;       // 0x2E
    buf[1] = PROTO_FUNC_REAR;    // 0x22
    buf[2] = 0x04;               // 数据长度4字节

    for (i = 0; i < 4; i++) {
        buf[3 + i] = Protocol_ScaleDistance(dist_cm[i]);
    }

    // 校验和为 func+len+4路data 的和取反
    buf[7] = Protocol_Checksum(buf + 1, 6);
}

void Protocol_BuildStatus(unsigned char *buf, unsigned char reverse)
{
    buf[0] = PROTO_HEADER;       // 0x2E
    buf[1] = PROTO_FUNC_STAT;    // 0x24
    buf[2] = 0x01;               // 数据长度1字节
    buf[3] = reverse ? 0x01 : 0x00;
    buf[4] = Protocol_Checksum(buf + 1, 3);
}
