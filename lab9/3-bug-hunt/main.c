#include <stdio.h>

int main(void)
{
	FILE *crew, *history, *total_file;
	char name[32];
	int cut, total = 0, check = 0;

	/* 1. add up everybody's cut */
	crew = fopen("crew.txt", "r");
	while (!feof(crew)) {
		fscanf(crew, "%31s %d", name, &cut);
		total += cut;
	}
	fclose(crew);
	printf("Total payout: $%d\n", total);

	/* 2. keep a history of every heist */
	history = fopen("history.txt", "w");
	fprintf(history, "heist paid $%d\n", total);
	fclose(history);

	/* 3. save the total in binary, then load it back to check it */
	total_file = fopen("total.bin", "w");
	fwrite(&total, sizeof(int), 1, total_file);

	total_file = fopen("total.bin", "rb");
	fread(&check, sizeof(int), 1, total_file);
	fclose(total_file);
	printf("Saved total: $%d\n", check);

	return 0;
}
