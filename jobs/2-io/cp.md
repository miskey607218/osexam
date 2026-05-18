# cp.c

## 功能

+ 复制单个文件
+ 不要求复制目录

## 编译

$ cc -o cp cp.c

## 运行

+ 把文件 cp.c 复制到 cp.bak

$ ./cp cp.c cp.bak

## 检查 cp.bak 的内容 

$ cat cp.bak
```
#include <stdio.h>
#include <unistd.h>

int main()
{
    return 0;
}
```
