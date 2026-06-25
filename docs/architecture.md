# 脚手架架构

这个仓库的核心是一个轻量 STC 8051 固件工程。它把系统依赖、Python 工具链、C 编译流程和文档资料分开管理，避免把 Windows 教学资料中的 Keil 工程直接作为当前构建入口。

## 顶层结构

| 路径                | 责任                                         |
| ------------------- | -------------------------------------------- |
| `src/`              | 当前可编译固件源码                           |
| `build/`            | 编译产物，运行 `task build` 生成             |
| `Taskfile.yml`      | 构建、下载、监视、清理、文档格式化和检查任务 |
| `devenv.nix`        | Nix/devenv 系统工具和环境变量                |
| `devenv.yaml`       | devenv 输入源配置                            |
| `pyproject.toml`    | Python 工具依赖声明                          |
| `uv.lock`           | Python 依赖锁定文件                          |
| `compile_flags.txt` | 编辑器/语言服务器 C 参数                     |
| `docs/`             | Markdown 文档库和配套附件                    |

## 工具链分工

| 层级        | 工具                         | 说明                                                                                   |
| ----------- | ---------------------------- | -------------------------------------------------------------------------------------- |
| 系统环境    | `devenv`、Nix                | 提供 `sdcc`、`go-task`、`uv`、串口工具和 USB 相关库                                    |
| Python 依赖 | `uv`                         | 锁定并运行 `stcgal[usb]`                                                               |
| C 编译      | `sdcc`、`packihx`、`makebin` | 编译 MCS-51/8051 C 代码并生成 HEX/BIN                                                  |
| 下载        | `stcgal`                     | 通过串口/USB 下载 STC 固件                                                             |
| 串口监视    | `picocom`                    | 打开目标板串口输出                                                                     |
| 文档        | Markdown、Prettier           | Markdown 作为主文档，Prettier 负责格式化，附件资料集中在 `docs/resources/attachments/` |

## 构建流程

```text
src/*.c
  -> sdcc
  -> build/main.ihx
  -> packihx
  -> build/main.hex
  -> stcgal
  -> STC MCU
```

默认变量来自 `Taskfile.yml`：

| 变量           | 默认值                                                             | 用途               |
| -------------- | ------------------------------------------------------------------ | ------------------ |
| `PROJECT`      | `main`                                                             | 输出文件名前缀     |
| `SRC_DIR`      | `src`                                                              | C 源码目录         |
| `BUILD_DIR`    | `build`                                                            | 构建输出目录       |
| `STC_PORT`     | `/dev/ttyUSB0`                                                     | 下载和串口默认设备 |
| `STC_BAUD`     | `4800`                                                             | 下载波特率         |
| `STCGAL_OPTS`  | `-P stc89a`                                                        | stcgal 下载参数    |
| `MONITOR_BAUD` | `10375`                                                            | 串口监视波特率     |
| `SDCCFLAGS`    | `-mmcs51 --std-sdcc11 --model-small --opt-code-size --out-fmt-ihx` | SDCC 编译参数      |
| `CPPFLAGS`     | `-Iinclude`                                                        | 头文件搜索参数     |

## 资料与源码边界

`docs/experiments/` 和 `docs/reference/` 面向阅读与检索，`docs/resources/attachments/` 保存配套资料包、Keil 工程、HEX、截图、视频和 Windows 工具。这些资料用于学习、对照和迁移，不参与当前 `task build`。

如果要把某个实验迁移到当前脚手架，建议只把必要的 `.c`/`.h` 源码复制或重写到 `src/` 或新的源码目录，再用 `SRC_DIR=... task build` 验证。
