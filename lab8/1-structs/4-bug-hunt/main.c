#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NMAX 16

typedef struct {
	char *plate;
	char color[NMAX];
	int price;
} Car;

Car *new_car(const char *plate, const char *color, int price)
{
	Car *c = malloc(sizeof(c));

	if (c == NULL)
		return NULL;

	c->plate = strdup(plate);
	strcpy(c->color, color);
	c->price = price;

	return c;
}

Car *clone_car(const Car *c, const char *new_plate)
{
	Car *copy = malloc(sizeof(*copy));

	if (copy == NULL)
		return NULL;

	*copy = *c;
	strcpy(copy->plate, new_plate);

	return copy;
}

/* fresh paint: new color, and the car loses 20% of its value */
void repaint(Car c, const char *color)
{
	strcpy(c.color, color);
	c.price = c.price * 80 / 100;
}

void print_car(const Car *c)
{
	printf("%s | %s | $%f\n", c->plate, c->color, c->price);
}

void free_car(Car *c)
{
	free(c);
	free(c->plate);
}

int main(void)
{
	Car *stolen = new_car("LS-1337", "red", 50000);
	Car *fake = clone_car(stolen, "VC-0420");

	repaint(*fake, "black");

	printf("original: ");
	print_car(stolen);
	printf("clone:    ");
	print_car(fake);

	free_car(stolen);
	free_car(fake);

	return 0;
}
