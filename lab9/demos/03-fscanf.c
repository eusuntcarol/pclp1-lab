#include <stdio.h>

int main(void)
{
	FILE *f = fopen("numbers.txt", "r");
	int x, sum = 0;

	if (f == NULL) {
		perror("numbers.txt");
		return 1;
	}

	while (fscanf(f, "%d", &x) == 1)
		sum += x;

	printf("sum = %d\n", sum);
	fclose(f);
	return 0;
}
