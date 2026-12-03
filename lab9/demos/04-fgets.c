#include <stdio.h>

int main(void)
{
	FILE *f = fopen("crew.txt", "r");
	char line[100];

	if (f == NULL) {
		perror("crew.txt");
		return 1;
	}

	while (fgets(line, sizeof(line), f) != NULL)
		printf("[%s]", line);

	fclose(f);
	return 0;
}
