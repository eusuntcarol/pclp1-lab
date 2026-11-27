#include <stdio.h>

typedef struct {
	char name[16];
	int health;
} Player;

void hit(Player *p, int damage)
{
	p->health -= damage;
}

int main(void)
{
	Player a = { "Rico", 100 };

	hit(&a, 30);
	printf("%s has %d health\n", a.name, a.health);

	return 0;
}
