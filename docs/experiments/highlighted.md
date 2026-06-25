# 精选实验

这一页汇总几个最常用的实验入口，便于和当前 `src/main.c` 脚手架对照。

## 点亮第一个 LED

| 资料 | 链接 |
|---|---|
| 示例源码 | [实验源码附录](source-code.md) |
| 接线图 | [接线图.jpg](../assets/images/image-024.jpg) |
| 基础实验 ZIP | [实验1：点亮第一个LED.zip](<../resources/attachments/1--基础实验例程/实验1：点亮第一个LED.zip>) |

当前脚手架的 `src/main.c` 已经是一个更小的 LED 翻转示例。迁移这个实验时，优先确认 LED 所在端口，再把延时和端口操作迁到 `src/main.c`。

## 串口通信

| 资料 | 链接 |
|---|---|
| 示例源码 | [实验源码附录](source-code.md) |
| 接线图 | [接线图.jpg](../assets/images/image-026.jpg) |
| 串口助手截图 | [串口助手设置截图.png](../assets/images/image-025.png) |
| 基础实验 ZIP | [实验21：串口通信.zip](<../resources/attachments/1--基础实验例程/实验21：串口通信.zip>) |

当前脚手架使用 `picocom` 作为 Linux 串口监视工具。Windows 串口助手可从 [tools/README.md](../tools/README.md) 查找。

## 串口控制跑马灯

| 资料 | 链接 |
|---|---|
| 实验说明 | [实验5 串口实验-串口通信控制跑马灯](../reference/source-documents/实验5%20串口实验-串口通信控制跑马灯.md) |

迁移时需要特别关注：

- Keil C51 的 `sbit`、`interrupt`、`using` 等写法与 SDCC 不完全一致。
- 串口初始化依赖晶振频率，当前 `src/main.c` 默认按 `11.0592 MHz` 估算延时。
- 如果实验使用中断，需要确认 SDCC 的中断函数声明方式。

## AD 模数转换

| 资料 | 链接 |
|---|---|
| 源码 | [实验源码附录](source-code.md) |
| 资料包 | [实验27：AD模数转换.zip](<../resources/attachments/1--基础实验例程/实验27：AD模数转换.zip>) |
| 教学课件 | [AD模数转换](../reference/slide-decks/01-AD模数转换.md) |
| 原理视频 | [AD模数转换工作原理.webm](<../resources/attachments/32. AD模数转换/AD模数转换工作原理.webm>) |
| 编程视频 | [AD模数转换编程.webm](<../resources/attachments/32. AD模数转换/AD模数转换编程.webm>) |

AD 实验包含 XPT2046 相关源码，迁移到当前脚手架时应把 `XPT2046.c` 和 `XPT2046.h` 与主程序一起纳入 `SRC_DIR`。
