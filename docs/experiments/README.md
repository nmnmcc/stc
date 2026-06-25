# 实验资料

实验资料分为三类：

| 类别               | 入口                                                             | 说明                                      |
| ------------------ | ---------------------------------------------------------------- | ----------------------------------------- |
| 基础实验例程       | [basic-examples.md](basic-examples.md)                           | 普中/51 常见外设实验包、源码附录和接线图  |
| 精选实验与迁移提示 | [highlighted.md](highlighted.md)                                 | LED、串口通信、串口跑马灯和 AD 等重点资料 |
| 实验说明文档       | [../reference/source-documents/](../reference/source-documents/) | 实验说明、报告模板和调试资料              |

## 使用原则

- `docs/resources/attachments/` 中的 Keil 工程、HEX 和构建产物作为附件资料，不是当前脚手架的构建入口。
- 示例 `.c`/`.h` 汇总在 [source-code.md](source-code.md)。当前工程使用 `sdcc`，迁移实验时优先从源码附录提取业务逻辑，再按 SDCC 语法修正寄存器、关键字和头文件。
- 接线图、串口助手截图和课件适合做学习对照，实际下载流程以 [编译、下载与串口监视](../workflows/build-flash-monitor.md) 为准。
