#include <stdio.h>
#include <unistd.h>

void mysys(char *command)
{
    system(command);
}

int main()
{
    /* 不要修改 main 函数 */
    puts("---");
    mysys("echo HELLO WORLD");
    puts("---");
    mysys("ls /");
    puts("---");
    return 0;
}
