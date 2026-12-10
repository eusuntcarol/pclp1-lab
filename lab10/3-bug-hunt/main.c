#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct member {
	char *name;
	int cut;
};

int by_cut(const void *a, const void *b)
{
	const struct member *x = a;
	const struct member *y = b;

	return y->cut - x->cut;
}

int main(void)
{
	FILE *f = fopen("crew.txt", "r");
	struct member *v;
	char buf[64];
	int cut, n = 0, cap = 2, total = 0, i;

	if (f == NULL) {
		perror("crew.txt");
		return 1;
	}

	v = malloc(cap * sizeof(struct member));
	if (v == NULL)
		return 1;

	while (fscanf(f, "%63s %d", buf, &cut) == 2) {
		if (n > cap) {
			cap = 2 * cap;
			v = realloc(v, cap);
			if (v == NULL)
				return 1;
		}
		v[n].name = malloc(strlen(buf));
		strcpy(v[n].name, buf);
		v[n].cut = cut;
		total += cut;
		n++;
	}
	fclose(f);

	qsort(v, n, sizeof(struct member), by_cut);

	printf("%d members, total $%d\n", n, total);
	for (i = 0; i < n; i++)
		printf("  %-6s $%d\n", v[i].name, v[i].cut);

	free(v);
	for (i = 0; i < n; i++)
		free(v[i].name);

	return 0;
}
