#include <stdio.h>

typedef struct {
	char name[16];
	int health;
	int money;
} Player;

int main(void)
{
	Player a = { "Rico", 100, 500 };
	Player b = a;

	b.money = 0;

	printf("a: %s %d %d\n", a.name, a.health, a.money);
	printf("b: %s %d %d\n", b.name, b.health, b.money);
	printf("sizeof(Player) = %zu\n", sizeof(Player));

	return 0;
}
