#include <stdio.h>

enum weapon { FISTS, KNIFE, PISTOL, WEAPON_COUNT };

int main(void)
{
	enum weapon w = PISTOL;

	printf("PISTOL = %d, WEAPON_COUNT = %d\n", w, WEAPON_COUNT);

	switch (w) {
	case FISTS:
		printf("punch\n");
		break;
	case KNIFE:
		printf("stab\n");
		break;
	default:
		printf("bang\n");
	}

	return 0;
}
