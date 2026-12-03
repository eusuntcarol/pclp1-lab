#include <stdio.h>

int main(void)
{
	int v[3] = {1, 2, 3};
	int n = 3;
	FILE *f = fopen("numbers.bin", "wb");

	if (f == NULL) {
		perror("numbers.bin");
		return 1;
	}

	fwrite(&n, sizeof(int), 1, f);
	fwrite(v, sizeof(int), n, f);

	fclose(f);
	return 0;
}
