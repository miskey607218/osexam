# openddir 函数

```c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

void list_dir(char *path)
{
    DIR *dir = opendir(path);
    struct dirent *entry;
    while (entry = readdir(dir)) {
        if (strcmp(entry->d_name, ".") == 0)
            continue;

        if (strcmp(entry->d_name, "..") == 0)
            continue;

        if (entry->d_type == DT_DIR)
            printf("dir  %s\n", entry->d_name);

        if (entry->d_type == DT_REG)
            printf("file %s\n", entry->d_name);
    }
    closedir(dir);
}

int main(int argc, char *argv[])
{
    list_dir("/etc");
    return 0;
}
```
