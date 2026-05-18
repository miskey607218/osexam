# ls.c

## 功能

+ 列出目录

## 编译

$ cc -o ls ls.c

## 创建测试文件

$ touch file0 file1 file2

## 列出当前目录

+ 如果没有任何参数，列出当前目录
+ 按如下格式输出

$ ./ls
```
file0
file1
file2
```

## 列出权限

+ 有 -l 选项时，列出文件权限
+ 按如下格式输出

$ ./ls -l
```
rw-rw-r-- file0
rw-rw-r-- file1
rw-rw-r-- file2
```

## 列出指定目录

+ 带有参数 /
+ 列出根目录 / 下的文件

$ ./ls / 
```
bin
boot
dev
etc
home
lib
mnt
proc
root
sbin
sys
tmp
usr
var
```
