#include <stdio.h>
#include <stddef.h>

struct A { char c; int x; char d; };
struct B { int x; char c; char d; };

int main(void)
{
	printf("A: sizeof %zu, x at %zu, d at %zu\n",
	       sizeof(struct A), offsetof(struct A, x), offsetof(struct A, d));
	printf("B: sizeof %zu, c at %zu, d at %zu\n",
	       sizeof(struct B), offsetof(struct B, c), offsetof(struct B, d));

	return 0;
}
