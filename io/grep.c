#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

void grep_file(char *pattern, char *filepath)
{
	FILE *fp = fopen(filepath, "r");
	if (fp == NULL)
		return;

	char line[4096];
	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (strstr(line, pattern) != NULL)
			printf("%s:%s", filepath, line);
	}

	fclose(fp);
}

void grep_dir(char *pattern, char *dirpath, char *prefix)
{
	DIR *dir = opendir(dirpath);
	if (dir == NULL)
		return;

	struct dirent *entry;
	while ((entry = readdir(dir)) != NULL)
	{
		if (strcmp(entry->d_name, ".") == 0)
			continue;
		if (strcmp(entry->d_name, "..") == 0)
			continue;

		char fullpath[1024];
		char display[1024];
		snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);
		snprintf(display, sizeof(display), "%s/%s", prefix, entry->d_name);

		struct stat attr;
		if (stat(fullpath, &attr) != 0)
			continue;

		if (S_ISDIR(attr.st_mode))
			grep_dir(pattern, fullpath, display);
		else if (S_ISREG(attr.st_mode))
			grep_file(pattern, fullpath);
	}

	closedir(dir);
}

int main(int argc, char *argv[])
{
	int recursive = 0;
	char *pattern = NULL;
	char *target = NULL;

	if (argc < 3)
	{
		fprintf(stderr, "usage: grep [-r] pattern file|dir\n");
		return 1;
	}

	int i = 1;
	if (strcmp(argv[1], "-r") == 0)
	{
		recursive = 1;
		i++;
	}

	pattern = argv[i++];
	target = argv[i];

	if (recursive)
		grep_dir(pattern, target, target);
	else
		grep_file(pattern, target);

	return 0;
}