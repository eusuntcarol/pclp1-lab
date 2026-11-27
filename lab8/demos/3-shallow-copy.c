#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	char *plate;
	int price;
} Car;

int main(void)
{
	Car a = { strdup("LS-1337"), 50000 };
	Car b = a;

	b.plate[0] = 'X';

	printf("a: %s\n", a.plate);
	printf("b: %s\n", b.plate);

	free(a.plate);
	return 0;
}
