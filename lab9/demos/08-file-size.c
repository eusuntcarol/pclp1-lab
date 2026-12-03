#include <stdio.h>

int main(void)
{
	FILE *f = fopen("numbers.bin", "rb");

	if (f == NULL) {
		perror("numbers.bin");
		return 1;
	}

	fseek(f, 0, SEEK_END);
	printf("numbers.bin has %ld bytes\n", ftell(f));

	fclose(f);
	return 0;
}
