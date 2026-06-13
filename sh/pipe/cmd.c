#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "cmd.h"
#include "parse.h"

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

void exec_pipe_cmd(int cmdc, struct cmd *cmdv)
{
    if (cmdc == 1) {
        exec_cmd(&cmdv[0]);
        return;
    }

    int fds[MAX_CMDC - 1][2];
    int i, j;

    for (i = 0; i < cmdc - 1; i++)
        pipe(fds[i]);

    for (i = 0; i < cmdc - 1; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            if (i > 0) {
                dup2(fds[i - 1][0], 0);
                close(fds[i - 1][0]);
                close(fds[i - 1][1]);
            }
            dup2(fds[i][1], 1);
            close(fds[i][0]);
            close(fds[i][1]);
            for (j = 0; j < cmdc - 1; j++) {
                if (j != i && j != i - 1) {
                    close(fds[j][0]);
                    close(fds[j][1]);
                }
            }
            exec_cmd(&cmdv[i]);
        }
    }

    dup2(fds[cmdc - 2][0], 0);
    close(fds[cmdc - 2][0]);
    close(fds[cmdc - 2][1]);
    for (j = 0; j < cmdc - 2; j++) {
        close(fds[j][0]);
        close(fds[j][1]);
    }
    exec_cmd(&cmdv[cmdc - 1]);
}
