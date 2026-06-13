#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

void mysys(char *command)
{
    system(command);
}

void sys(char *command)
{
	char *words[64];
	int wordc = 0;

	char *token = strtok(command, " ");
	while (token != NULL)
	{
		words[wordc++] = token;
		token = strtok(NULL, " ");
	}
	words[wordc] = NULL;

	pid_t pid = fork();
	if (pid == 0)
	{
		execvp(words[0], words);
		_exit(1);
	}
	else
	{
		wait(NULL);
	}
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
