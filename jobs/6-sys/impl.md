# sys.c 框架代码

## 框架代码

1. 在以下框架代码的基础上完成
2. 不要修改框架代码，尤其是 main 函数输出的部分

```
#include <stdio.h>
#include <unistd.h>

void sys(char *command)
{
    /* 实现该函数 */
}

int main()
{
    /* 不要修改 main 函数 */
    puts("---");
    sys("echo HELLO WORLD");
    puts("---");
    sys("ls /");
    puts("---");
    return 0;
}
```

## 实现提示

1. 把 command 分割为多个单词
   + 保存到 words 数组中
   + 需要使用 strtok 函数

2. 例子
   - "echo HELLO WORLD";
   - wordc = 4
   - char *words[4] = {"echo", "HELLO", "WORLD", NULL};

3. fork 创建子进程
   + 子进程 execvp(words[0], words)
   + 父进程 wait 子进程结束
