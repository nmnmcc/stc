# 硬件连接

当前脚手架默认使用串口 ISP 下载 STC 固件，并用串口终端观察程序输出。

## USB-TTL 基本接线

| USB-TTL | MCU                  |
| ------- | -------------------- |
| `TXD`   | `RXD`                |
| `RXD`   | `TXD`                |
| `GND`   | `GND`                |
| `VCC`   | 按开发板供电设计决定 |

注意事项：

- 下载前确认 USB-TTL 电平与目标板兼容，常见 8051 开发板多为 5V TTL。
- 必须共地，否则串口通信不稳定或无法下载。
- `stcgal` 等待目标时，重新上电或复位目标板进入 ISP。

## 示例程序引脚

当前 `src/main.c` 周期性翻转 `P1.0`：

```c
P1 ^= 0x01;
```

如果开发板的 LED 不在 P1.0，需要根据原理图或实验接线图调整端口位。

## 实验接线图

常用实验的接线图可以从 [实验资料索引](../experiments/basic-examples.md) 进入，完整附件见 [resources/attachments/](../resources/attachments/)。
