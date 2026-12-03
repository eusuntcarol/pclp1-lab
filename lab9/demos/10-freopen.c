#include <stdio.h>

int main(void)
{
	freopen("out.txt", "w", stdout);

	printf("this goes to out.txt, not to the screen\n");
	return 0;
}
