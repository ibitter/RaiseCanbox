typedef unsigned char u8;  
typedef unsigned int u16;  
u8 Protocol_ScaleDistance(u16 distance_cm);  
void Protocol_BuildRear(unsigned char *buf, unsigned int *dist_cm);  
void Protocol_BuildStatus(unsigned char *buf, unsigned char reverse);  
unsigned char Protocol_Checksum(unsigned char *data, unsigned char len);  
void main(void) {}  
