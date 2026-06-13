#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

void print_perms(mode_t mode)
{
	putchar((mode & S_IRUSR) ? 'r' : '-');
	putchar((mode & S_IWUSR) ? 'w' : '-');
	putchar((mode & S_IXUSR) ? 'x' : '-');
	putchar((mode & S_IRGRP) ? 'r' : '-');
	putchar((mode & S_IWGRP) ? 'w' : '-');
	putchar((mode & S_IXGRP) ? 'x' : '-');
	putchar((mode & S_IROTH) ? 'r' : '-');
	putchar((mode & S_IWOTH) ? 'w' : '-');
	putchar((mode & S_IXOTH) ? 'x' : '-');
}

void list_dir(char *path, int long_fmt)
{
	DIR *dir = opendir(path);
	if (dir == NULL)
	{
		perror("opendir");
		return;
	}

	struct dirent *entry;
	while ((entry = readdir(dir)) != NULL)
	{
		if (strcmp(entry->d_name, ".") == 0)
			continue;
		if (strcmp(entry->d_name, "..") == 0)
			continue;

		if (long_fmt)
		{
			char fullpath[1024];
			snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
			struct stat attr;
			if (stat(fullpath, &attr) == 0)
			{
				print_perms(attr.st_mode);
				putchar(' ');
			}
		}
		printf("%s\n", entry->d_name);
	}

	closedir(dir);
}

int main(int argc, char *argv[])
{
	int long_fmt = 0;
	char *path = ".";

	for (int i = 1; i < argc; i++)
	{
		if (strcmp(argv[i], "-l") == 0)
			long_fmt = 1;
		else
			path = argv[i];
	}

	list_dir(path, long_fmt);
	return 0;
}