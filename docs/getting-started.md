# 快速上手

本项目用于在 Linux/Nix 环境中开发 STC 8051 兼容单片机程序。系统工具由 `devenv` 提供，Python 下载工具由 `uv` 锁定，编译和烧录入口统一在 `Taskfile.yml`。

## 进入开发环境

```sh
devenv shell
```

如果已经启用 `direnv`：

```sh
direnv allow
```

进入环境时会执行 `uv sync --frozen`，确保 Python 依赖与 `uv.lock` 一致。也可以手动同步：

```sh
task sync
```

## 构建默认固件

```sh
task
```

默认源文件来自 `src/*.c`，输出到：

- `build/main.ihx`
- `build/main.hex`

当前 `src/main.c` 是 P1.0 翻转示例，可用于验证编译链路和最小硬件连通性。

## 下载到单片机

默认端口是 `/dev/ttyUSB0`：

```sh
task flash
```

如果设备端口不同：

```sh
PORT=/dev/ttyACM0 task flash
```

`stcgal` 等待目标连接时，需要给单片机重新上电或复位，使芯片进入 ISP bootloader。

## 打开串口监视

```sh
task monitor
```

默认参数：

- `STC_PORT=/dev/ttyUSB0`
- `STC_BAUD=4800`
- `STCGAL_OPTS=-P stc89a`
- `MONITOR_BAUD=10375`

默认下载配置来自实机验证的 CH340 + STC89C516：`stc89a + 4800`。其他芯片或下载器可在命令前临时覆盖 `STC_BAUD` 和 `STCGAL_OPTS`。
默认串口监视波特率来自当前 STC89C516 与 Task02 的实测结果：`10375`。如果换用标准 `11.0592 MHz` 晶振或其他固件，可临时覆盖 `MONITOR_BAUD`。

临时覆盖示例：

```sh
PORT=/dev/ttyUSB0 MONITOR_BAUD=115200 task monitor
```

## 常用命令

| 命令                     | 用途                    |
| ------------------------ | ----------------------- |
| `task env`               | 显示工具版本和默认变量  |
| `task sync`              | 同步 Python 依赖        |
| `task build`             | 编译 Intel HEX 固件     |
| `task bin`               | 生成二进制固件          |
| `task flash`             | 编译并下载              |
| `task monitor`           | 打开串口终端            |
| `task ports`             | 列出常见串口和 USB 设备 |
| `task size`              | 查看 SDCC 内存摘要      |
| `task clean`             | 清理 `build/`           |
| `task docs`              | 列出 Markdown 文档入口  |
| `task docs:format`       | 格式化 Markdown 文档    |
| `task docs:format:check` | 检查 Markdown 文档格式  |
| `task docs:check`        | 检查 Markdown 本地链接  |
