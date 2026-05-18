# Makefile

## 功能

+ 为 project 目录下源文件编写 Makefile
+ 要求使用变量

## 文件 min.h

% f0 = loadFile project/min.h

## 文件 min.c

% f1 = loadFile project/min.c

## 文件 max.h

% f2 = loadFile project/max.h

## 文件 max.c

% f3 = loadFile project/max.c

## 文件 main.c

% f4 = loadFile project/main.c

## 文件 Makefile

+ 请编写 Makefile
+ 要求使用变量

% f5 = loadFile project/Makefile

## make

+ 生成可执行文件 app
+ **注意, 可执行文件名一定是 app**

$ cd project
$ make
```
cc -c min.c
cc -c max.c
cc -c main.c
cc -o app main.o min.o max.o
```

## 执行 app

$ ./app
```
min = 1
max = 2
```
