#include <stdio.h>

typedef union {
	unsigned int money;
	unsigned char bytes[4];
} Save;

int main(void)
{
	Save s;

	s.money = 0x11223344;

	printf("sizeof(Save) = %zu\n", sizeof(Save));
	printf("&s.money    = %p\n", (void *)&s.money);
	printf("&s.bytes[0] = %p\n", (void *)&s.bytes[0]);
	printf("bytes: %02X %02X %02X %02X\n",
	       s.bytes[0], s.bytes[1], s.bytes[2], s.bytes[3]);

	return 0;
}
