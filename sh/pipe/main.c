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

void parse_cmd(char *cmd, char *words[], int max)
{
	int wordc = 0;
	char *token = strtok(cmd, " ");
	while (token != NULL && wordc < max - 1) {
		if (strcmp(token, "<") == 0) {
			token = strtok(NULL, " ");
			if (token == NULL) break;
			int fd = open(token, O_RDONLY);
			dup2(fd, 0);
			close(fd);
		} else if (strcmp(token, ">") == 0) {
			token = strtok(NULL, " ");
			if (token == NULL) break;
			int fd = open(token, O_WRONLY | O_CREAT | O_TRUNC, 0666);
			dup2(fd, 1);
			close(fd);
		} else {
			words[wordc++] = token;
		}
		token = strtok(NULL, " ");
	}
	words[wordc] = NULL;
}

int main(int argc, char *argv[])
{
	while (1) {
		char line[100];
		write(1, "> ", 2);
		read_line(line, sizeof(line));

		if (strlen(line) == 0)
			continue;

		int cmdc = 0;
		char *cmds[64];
		char *tok = strtok(line, "|");
		while (tok != NULL) {
			cmds[cmdc++] = tok;
			tok = strtok(NULL, "|");
		}

		if (cmdc == 1) {
			char *words[64];
			parse_cmd(cmds[0], words, 64);

			if (builtin(words))
				continue;

			pid_t pid = fork();
			if (pid == 0) {
				execvp(words[0], words);
				_exit(1);
			}
			wait(NULL);
			continue;
		}

		int i, fds[64][2];
		for (i = 0; i < cmdc - 1; i++)
			pipe(fds[i]);

		for (i = 0; i < cmdc; i++) {
			pid_t pid = fork();
			if (pid == 0) {
				if (i > 0) {
					dup2(fds[i - 1][0], 0);
					close(fds[i - 1][0]);
					close(fds[i - 1][1]);
				}
				if (i < cmdc - 1) {
					dup2(fds[i][1], 1);
					close(fds[i][0]);
					close(fds[i][1]);
				}
				char *words[64];
				parse_cmd(cmds[i], words, 64);
				execvp(words[0], words);
				_exit(1);
			}
		}

		for (i = 0; i < cmdc - 1; i++) {
			close(fds[i][0]);
			close(fds[i][1]);
		}

		for (i = 0; i < cmdc; i++)
			wait(NULL);
	}
	return 0;
}