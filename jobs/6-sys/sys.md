# sys 函数

## 功能 

```
void sys(char *command);
```

+ 实现函数 sys
  - 用于执行系统命令 command
  - sys 的功能与系统函数 system 相同

+ 参考 API 
  - https://man7.org/linux/man-pages/man3/system.3.html

## 要求

+ 用进程管理相关系统调用自己实现一遍
  - 你的实现要使用 fork/exec/wait 系统调用
  - 3个都要用到

+ 不能调用系统函数 system 的功能
+ 不能调用系统程序 sh 的功能


