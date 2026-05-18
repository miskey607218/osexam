# grep.c

## 功能

+ 打印包含指定字符串的行
+ 不要求实现正则匹配
+ 要求实现 -r 的功能
+ 使用 fgets 逐行读取

## 需要使用的 API

+ opendir 
+ readdir 
+ closedir
+ stat
+ fgets 

## 编译

$ cc -o grep grep.c

## grep 单个文件

+ 在文件 grep.c 中查找包含有字符串 main 的行

$ ./grep main grep.c
```
int main(int argc, char *argv[])
```

## grep -r 目录

+ -r 选项
  - 用于递归地搜索指定目录
  - 及其所有子目录中的文件
+ 查找 nuaaos 目录下
  - 所有查找包含有字符串 main 的行
+ 打印输出 2 列
  - 完整的文件路径
  - 匹配的行

$ grep -r main nuaaos
```
nuaaos/job1/hello.c:int main()
nuaaos/job1/echo.c:int main()
nuaaos/job2/cat.c:int main()
nuaaos/job2/ls.c:int main()
nuaaos/job2/cp.c:int main()
nuaaos/job2/grep.c:int main()
```
