#include <stdio.h>

int main(void)
{
	FILE *f = fopen("log.txt", "a");

	if (f == NULL) {
		perror("log.txt");
		return 1;
	}

	fprintf(f, "game saved\n");
	fclose(f);
	return 0;
}
