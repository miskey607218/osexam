#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

void read_line(char *buf, int size)
{
	if (fgets(buf, size, stdin) == NULL)
	{
		_exit(0);
	}
	int len = strlen(buf);
	if (len > 0 && buf[len - 1] == '\n')
		buf[len - 1] = '\0';
}

int main(int argc, char *argv[])
{
	while (1) {
		char line[100];
		write(1, "> ", 2);
		read_line(line, sizeof(line));

		if (strlen(line) == 0)
			continue;

		char *words[64];
		int wordc = 0;
		char *token = strtok(line, " ");
		while (token != NULL) {
			words[wordc++] = token;
			token = strtok(NULL, " ");
		}
		words[wordc] = NULL;

		pid_t pid = fork();
		if (pid == 0) {
			execvp(words[0], words);
			_exit(1);
		} else {
			wait(NULL);
		}
	}
	return 0;
}