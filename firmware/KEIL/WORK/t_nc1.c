typedef unsigned char u8;  
typedef unsigned int u16;  
typedef unsigned long u32;  
volatile u8 g_reverse;  
volatile u16 g_tick10ms;  
void ParseRadarFrame(unsigned char *buf, unsigned char len);  
u16 MedianFilter(u8 ch, u16 val);  
unsigned char Protocol_Checksum(unsigned char *data, unsigned char len);  
void main(void) {}  
