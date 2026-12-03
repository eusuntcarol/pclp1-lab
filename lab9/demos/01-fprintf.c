#include <stdio.h>

int main(void)
{
	FILE *f = fopen("hello.txt", "w");

	fprintf(f, "Welcome to Vice Port!\n");
	fprintf(f, "Money: %d\n", 500);

	fclose(f);
	return 0;
}
