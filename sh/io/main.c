#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/types.h>

void read_line(char *buf, int size)
{
	if (fgets(buf, size, stdin) == NULL)
		_exit(0);
	int len = strlen(buf);
	if (len > 0 && buf[len - 1] == '\n')
		buf[len - 1] = '\0';
}

int builtin(char *words[])
{
	if (strcmp(words[0], "exit") == 0)
		exit(0);

	if (strcmp(words[0], "cd") == 0)
	{
		if (words[1] != NULL)
			chdir(words[1]);
		return 1;
	}

	return 0;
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

		if (builtin(words))
			continue;

		pid_t pid = fork();
		if (pid == 0) {
			int i;
			for (i = 0; i < wordc; i++) {
				if (strcmp(words[i], "<") == 0 && words[i + 1] != NULL) {
					int fd = open(words[i + 1], O_RDONLY);
					dup2(fd, 0);
					close(fd);
					words[i] = NULL;
				}
				if (strcmp(words[i], ">") == 0 && words[i + 1] != NULL) {
					int fd = open(words[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
					dup2(fd, 1);
					close(fd);
					words[i] = NULL;
				}
			}
			execvp(words[0], words);
			_exit(1);
		} else {
			wait(NULL);
		}
	}
	return 0;
}