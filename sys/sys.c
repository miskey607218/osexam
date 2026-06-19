#include <stdio.h>       /* puts, perror */
#include <unistd.h>      /* fork, execvp, _exit */
#include <string.h>      /* strcpy, strtok */
#include <sys/wait.h>    /* wait */
#include <sys/types.h>   /* pid_t */

/*
 * sys(command): 执行一条系统命令
 *   功能等价于标准库函数 system(command)
 *   使用 fork/exec/wait 自实现, 禁止调用 system() 或 sh
 */
void sys(char *command)
{
    /* ------ 阶段1: 命令分词 ------ */
    char *words[64];               /* argv 数组, 最多 64 个单词 */
    int wordc = 0;                 /* 实际单词数 */

    char buf[256];                 /* 可写缓冲区 (字符串字面量在只读段,
                                       strtok 会原地修改, 必须先拷贝) */
    strcpy(buf, command);
    char *token = strtok(buf, " ");   /* 按空格切分第一个单词 */
    while (token != NULL) {
        words[wordc++] = token;       /* 保存单词指针 */
        token = strtok(NULL, " ");    /* 继续切分后续单词 */
    }
    words[wordc] = NULL;              /* execvp 要求 argv 以 NULL 结尾 */

    /* ------ 阶段2: fork + exec + wait ------ */
    pid_t pid = fork();               /* 创建子进程 */
    if (pid == 0) {
        /* 子进程: 执行命令 */
        execvp(words[0], words);      /* 在 PATH 中搜索 words[0], 替换进程映像 */
        _exit(1);                     /* execvp 失败才走到这里 (如命令不存在) */
    } else {
        /* 父进程: 等待子进程结束 */
        wait(NULL);                   /* 阻塞直到子进程退出, 防止僵尸进程 */
    }
}

int main()
{
    /* 不要修改 main 函数 */
    puts("---");
    sys("echo HELLO WORLD");          /* 测试1: 执行 echo */
    puts("---");
    sys("ls /");                      /* 测试2: 执行 ls / */
	sys("date");
	sys("cat /etc/hostname");
    puts("---");
    return 0;
}