# 生产者和消费者

[](pc1.md)
[](pc2.md)

graph TD
    %% 样式定义
    style Start fill:#f9f,stroke:#333,stroke-width:2px
    style End fill:#9f9,stroke:#333,stroke-width:2px
    style Buf1 fill:#bbf,stroke:#333,stroke-width:2px
    style Buf2 fill:#bbf,stroke:#333,stroke-width:2px

    Start([程序开始: main]) --> Init[初始化 锁/条件变量/信号量]
    Init --> Create[创建 3 个线程: producer, calculator, consumer]
    
    subgraph 线程1: 生产者 (producer)
        P_Start[循环 8 次] --> P_Sync[同步检查: 缓冲区1是否有空位?]
        P_Sync --> P_Lock[获取临界区锁 1]
        P_Lock --> P_Write[将小写字母放入 buffer1]
        P_Write --> P_Unlock[释放锁 1 并唤醒/通知计算者]
    end

    subgraph 线程2: 计算者 (calculator)
        C_Start[循环 8 次] --> C_Sync1[同步检查: 缓冲区1是否有数据?]
        C_Sync1 --> C_Lock1[获取临界区锁 1]
        C_Lock1 --> C_Read1[从 buffer1 取出小写字母]
        C_Read1 --> C_Unlock1[释放锁 1 并唤醒/通知生产者]
        
        C_Unlock1 --> C_Calc[业务处理: 小写字母 -> 大写字母]
        
        C_Calc --> C_Sync2[同步检查: 缓冲区2是否有空位?]
        C_Sync2 --> C_Lock2[获取临界区锁 2]
        C_Lock2 --> C_Write2[将大写字母放入 buffer2]
        C_Write2 --> C_Unlock2[释放锁 2 并唤醒/通知消费者]
    end

    subgraph 线程3: 消费者 (consumer)
        Con_Start[循环 8 次] --> Con_Sync[同步检查: 缓冲区2是否有数据?]
        Con_Sync --> Con_Lock[获取临界区锁 2]
        Con_Lock --> Con_Read[从 buffer2 取出大写字母]
        Con_Read --> Con_Unlock[释放锁 2 并唤醒/通知计算者]
        Con_Unlock --> Con_Print[标准输出: 打印大写字母]
    end

    %% 数据流向与依赖关系
    P_Write -. 投递数据 .-> Buf1[(环形缓冲区 1)]
    Buf1 -. 读取数据 .-> C_Read1
    C_Write2 -. 投递数据 .-> Buf2[(环形缓冲区 2)]
    Buf2 -. 读取数据 .-> Con_Read

    %% 结束收尾
    Create --> Wait[pthread_join 等待所有线程结束]
    P_Unlock --> Wait
    C_Unlock2 --> Wait
    Con_Print --> Wait
    Wait --> Destroy[销毁/释放同步资源]
    Destroy --> End([程序退出])