#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

void dump_type(struct stat *attr)
{
    switch (attr->st_mode & S_IFMT) {
        case S_IFDIR:  
            printf("directory\n");               
            break;

        // text or binary
        case S_IFREG:  
            printf("regular\n");  
            break;

        default:       
            printf("unknown?\n");                
            break;
    }

    if (S_ISDIR(attr->st_mode)) 
        puts("DIRECTORY");               
    if (S_ISREG(attr->st_mode)) 
        puts("REGULAR");               
}

void dump_mode(struct stat *attr)
{
    int mode = attr->st_mode & 0x1ff;
    printf("mode = %x\n", mode);

    int u = (mode >> 6) & 7;
    int g = (mode >> 3) & 7;
    int o = mode & 7; 
    printf("u = %x\n", u);
    printf("g = %x\n", g);
    printf("o = %x\n", o);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("usage: program file\n");
        return 0;
    }

    char *path = argv[1];
    struct stat attr;
    stat(path, &attr);

    dump_type(&attr);

    int size = attr.st_size & 0x1ff;
    printf("size = %d\n", size);

    dump_mode(&attr);

    return 0;
}
