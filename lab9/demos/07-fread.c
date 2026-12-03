#include <stdio.h>

#define NMAX 100

int main(void)
{
	int v[NMAX];
	int n, i;
	FILE *f = fopen("numbers.bin", "rb");

	if (f == NULL) {
		perror("numbers.bin");
		return 1;
	}

	fread(&n, sizeof(int), 1, f);
	fread(v, sizeof(int), n, f);
	fclose(f);

	for (i = 0; i < n; i++)
		printf("%d ", v[i]);
	printf("\n");
	return 0;
}
