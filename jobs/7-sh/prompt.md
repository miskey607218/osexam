# 特别注意

+ 命令提示符是 "> "，有一个空格
+ 在程序 main.c 中，不要修改 write(1, "> ", 2) 这一行

```c
int main(int argc, char *argv[])
{
    while (1) {
        char line[100];
        write(1, "> ", 2);
        read_line(line, sizeof(line));

        ...
    }
    return 0;
}
```
