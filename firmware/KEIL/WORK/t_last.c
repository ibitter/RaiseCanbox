typedef unsigned char u8;  
u8 foo(unsigned char *d, unsigned char l);  
void main(void) {}  
u8 Protocol_ScaleDistance(u16 distance_cm);  
void Protocol_BuildRear(unsigned char *buf, unsigned int *dist_cm);  
void Protocol_BuildStatus(unsigned char *buf, unsigned char reverse);  
unsigned char Protocol_Checksum(unsigned char *data, unsigned char len);  
void main(void) {}  
