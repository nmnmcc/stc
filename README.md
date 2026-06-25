# STC 单片机开发环境

这是一个基于 `devenv`/Nix + `uv` 的 STC 8051 开发环境。

Nix 只负责系统层工具和 C 层级依赖：

- `sdcc`：编译 MCS-51/8051 C 代码
- `picocom`/`minicom`：串口调试
- `srecord`、`usbutils`、`libusb`：HEX/BIN、USB 和运行时库
- `python`、`uv`、`go-task`：Python 解释器、依赖管理和任务入口
- `prettier`：Markdown 文档格式化

Python 依赖由 `uv` 管理并锁定在 `uv.lock`：

- `stcgal[usb]`：通过串口/USB 下载 STC 固件
- `pyserial`、`pyusb`、`tqdm` 等传递依赖

## 进入环境

```sh
devenv shell
```

进入环境时会执行 `uv sync --frozen`，按照 `uv.lock` 同步 `.venv`。也可以手动执行：

```sh
task sync
```

如果你使用 `direnv`：

```sh
direnv allow
```

## 编译

```sh
task
```

默认会把 `src/*.c` 编译成：

- `build/main.ihx`
- `build/main.hex`

示例程序会翻转 `P1.0`，适合作为 STC89/STC12/STC15 一类 8051 兼容芯片的最小连通性测试。晶振默认按 `11.0592 MHz` 估算，实际项目可在 `src/main.c` 里调整 `FOSC_HZ`。

## 下载

先接好 USB-TTL：

- USB-TTL `TXD` 接 MCU `RXD`
- USB-TTL `RXD` 接 MCU `TXD`
- 共地 `GND`

然后执行：

```sh
task flash
```

默认端口是 `/dev/ttyUSB0`。如果你的设备在别的端口：

```sh
PORT=/dev/ttyACM0 task flash
```

`stcgal` 等待连接时，给单片机重新上电，或按复位让它进入 ISP bootloader。

## 串口监视

```sh
task monitor
```

默认串口参数：

- `STC_PORT=/dev/ttyUSB0`
- `STC_BAUD=4800`
- `STCGAL_OPTS=-P stc89a`
- `MONITOR_BAUD=10375`

默认下载配置按本项目实测的 CH340 + STC89C516 设置：`stc89a + 4800`。如果换用其他 STC 型号或下载器，可临时覆盖 `STC_BAUD` 和 `STCGAL_OPTS`。
默认串口监视波特率按当前 STC89C516 实测晶振和 Task02 串口配置设置为 `10375`。如果换用标准 `11.0592 MHz` 晶振或其他固件，可临时覆盖 `MONITOR_BAUD`。

也可以临时覆盖：

```sh
PORT=/dev/ttyUSB0 MONITOR_BAUD=115200 task monitor
```

## 文档库

`docs/` 已整理为结构化 Markdown 文档库：

- [文档入口](docs/README.md)
- [脚手架架构](docs/architecture.md)
- [实验资料](docs/experiments/README.md)
- [课件与视频资料](docs/reference/courseware.md)
- [附件清单](docs/resources/inventory.md)

文档库以 Markdown 为主，配套资料包、视频、工具、图片、Keil 工程和 HEX 等集中放在附件区。格式化和检查文档：

```sh
task docs:format
task docs:format:check
task docs:check
```

## 常用命令

```sh
task env               # 显示工具和默认值
task sync              # 按 uv.lock 同步 Python 依赖
task ports             # 列出常见串口和 USB 设备
task clean             # 清理 build/
task flash             # 编译并下载
task monitor           # 用 picocom 打开串口
task docs              # 列出文档入口
task docs:format       # 用 Prettier 格式化 Markdown 文档
task docs:format:check # 检查 Markdown 文档格式
task docs:check        # 检查 Markdown 本地链接
```

如果遇到 `Permission denied` 无法打开串口，把当前用户加入串口设备所在用户组。常见 Linux 发行版通常是 `dialout`：

```sh
sudo usermod -aG dialout "$USER"
```

然后注销并重新登录。
