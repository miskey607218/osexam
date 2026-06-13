#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "cmd.h"

void exec_cmd(struct cmd *cmd)
{
    if (cmd->input != NULL) {
        int fd = open(cmd->input, O_RDONLY);
        if (fd < 0) {
            perror("open input");
            exit(1);
        }
        dup2(fd, 0);
        close(fd);
    }

    if (cmd->output != NULL) {
        int fd = open(cmd->output, O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if (fd < 0) {
            perror("open output");
            exit(1);
        }
        dup2(fd, 1);
        close(fd);
    }

    execvp(cmd->argv[0], cmd->argv);
    perror("exec");
    exit(1);
}

int builtin_cmd(struct cmd *cmd)
{
    if (cmd->argc == 0)
        return 0;

    if (strcmp(cmd->argv[0], "exit") == 0) {
        exit(0);
    }

    if (strcmp(cmd->argv[0], "cd") == 0) {
        char *dir = cmd->argv[1];
        if (dir == NULL)
            dir = getenv("HOME");
        if (chdir(dir) != 0)
            perror("cd");
        return 1;
    }

    if (strcmp(cmd->argv[0], "pwd") == 0) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != NULL)
            printf("%s\n", cwd);
        return 1;
    }

    return 0;
}
