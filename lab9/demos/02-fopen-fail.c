#include <stdio.h>

int main(void)
{
	FILE *f = fopen("missing.txt", "r");

	if (f == NULL) {
		perror("missing.txt");
		return 1;
	}

	printf("opened\n");
	fclose(f);
	return 0;
}
