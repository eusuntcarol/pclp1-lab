#include <stdio.h>

int main(void)
{
	FILE *f = fopen("windows.txt", "r");
	int c;

	if (f == NULL) {
		perror("windows.txt");
		return 1;
	}

	while ((c = fgetc(f)) != EOF)
		printf("%d ", c);
	printf("\n");

	fclose(f);
	return 0;
}
