#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc < 3)
	{
		fprintf(stderr, "usage: cp src dst\n");
		return 1;
	}

	FILE *src = fopen(argv[1], "rb");
	if (src == NULL)
	{
		perror("fopen src");
		return 1;
	}

	FILE *dst = fopen(argv[2], "wb");
	if (dst == NULL)
	{
		perror("fopen dst");
		fclose(src);
		return 1;
	}

	int c;
	while ((c = fgetc(src)) != EOF)
		fputc(c, dst);

	fclose(src);
	fclose(dst);
	return 0;
}