#include <stdio.h>
#include <stddef.h>

struct A { char c; int x; char d; };
struct B { int x; char c; char d; };
struct C { char c; int x; char d; } __attribute__((packed));

int main(void)
{
	printf("A: sizeof %zu, x at %zu, d at %zu\n",
	       sizeof(struct A), offsetof(struct A, x), offsetof(struct A, d));
	printf("B: sizeof %zu, c at %zu, d at %zu\n",
	       sizeof(struct B), offsetof(struct B, c), offsetof(struct B, d));
	printf("C: sizeof %zu, x at %zu, d at %zu\n",
	       sizeof(struct C), offsetof(struct C, x), offsetof(struct C, d));

	return 0;
}
