#include <stdio.h>

int main(int argc,char *argv[])
{
    int i;
    for(int i=1;i<=argc-1;i++)
    {
        if(i>1) 
            putchar(' ');
        printf("%s",argv[i]);
    }
    
    putchar('\n');
    return 0;
}