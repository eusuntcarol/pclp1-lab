#include <stdio.h>

union number {
	int value;
	unsigned char bytes[4];
};

int main(void)
{
	union number n;
	int i;

	n.value = 2500;

	for (i = 0; i < 4; i++)
		printf("%02x ", n.bytes[i]);
	printf("\n");
	return 0;
}
