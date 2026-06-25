# 编译、下载与串口监视

这一页把日常固件开发动作串起来：先确认串口，再构建 HEX，最后下载和监视运行状态。

## 1. 查看环境

```sh
task env
```

重点确认：

- `sdcc` 可用。
- `stcgal` 可用。
- 默认端口是否符合当前设备。

## 2. 查找串口

```sh
task ports
```

常见设备名：

| 系统/芯片 | 常见端口 |
|---|---|
| Linux USB-TTL | `/dev/ttyUSB0` |
| Linux CDC ACM | `/dev/ttyACM0` |
| Windows CH340 | `COM3`、`COM4` 等 |

Linux 下如果出现 `Permission denied`，通常需要把用户加入串口设备所在用户组：

```sh
sudo usermod -aG dialout "$USER"
```

注销并重新登录后生效。

## 3. 编译

```sh
task build
```

更换项目名和源码目录：

```sh
PROJECT=uart SRC_DIR=src task build
```

生成二进制：

```sh
task bin
```

## 4. 下载

```sh
task flash
```

指定端口：

```sh
PORT=/dev/ttyUSB1 task flash
```

指定 HEX：

```sh
task flash -- build/main.hex
```

下载时如果 `stcgal` 停在等待连接状态，给目标板重新上电或复位。

## 5. 串口监视

```sh
task monitor
```

指定监视波特率：

```sh
MONITOR_BAUD=115200 task monitor
```

退出 `picocom` 的默认方式是 `Ctrl-A` 后按 `Ctrl-X`。

