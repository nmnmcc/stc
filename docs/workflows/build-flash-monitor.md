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

| 系统/芯片     | 常见端口          |
| ------------- | ----------------- |
| Linux USB-TTL | `/dev/ttyUSB0`    |
| Linux CDC ACM | `/dev/ttyACM0`    |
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

### STC89C516 实测参数

本项目默认下载配置已经按 CH340 串口转换器和 STC89C516 的实测结果设置为 `stc89a + 4800`。默认情况下直接执行：

```sh
task flash
```

等价的显式参数写法是：

```sh
PORT=/dev/ttyUSB0 STC_BAUD=4800 STCGAL_OPTS='-P stc89a' task flash
```

如果 Linux 下当前用户没有串口权限，可临时给当前 `/dev/ttyUSB0` 加 ACL：

```sh
run0 setfacl -m u:$(id -un):rw /dev/ttyUSB0
```

长期使用时仍建议把用户加入串口设备所在用户组。若手动重启时出现 `Input/output error`，通常是 CH340 也被断电并重新枚举；下载时尽量保持 USB 串口不掉线，只让目标 MCU 复位或重新上电进入 ISP。

## 5. 串口监视

当前 STC89C516 在 Task02 串口配置下实测使用 `10375` 可以稳定读写，项目默认 `MONITOR_BAUD` 已设为 `10375`。
如果当前 shell 仍保留旧的 `MONITOR_BAUD` 环境变量，先执行 `unset MONITOR_BAUD`，或重新进入 devenv/direnv 环境。

```sh
task monitor
```

指定监视波特率：

```sh
MONITOR_BAUD=115200 task monitor
```

退出 `picocom` 的默认方式是 `Ctrl-A` 后按 `Ctrl-X`。
