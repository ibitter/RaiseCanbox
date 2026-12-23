#include "stc8h.h"  
#include "config.h"  
volatile u8 g_reverse;  
volatile u16 g_tick10ms;  
void ParseRadarFrame(unsigned char *buf, unsigned char len);  
u16 MedianFilter(u8 ch, u16 val);  
unsigned char Protocol_Checksum(unsigned char *data, unsigned char len);  
void main(void) {}  
