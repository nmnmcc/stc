# 工具与驱动

当前脚手架默认使用 Linux/Nix 工具链。Windows 驱动、烧录软件和串口助手集中放在附件区，供课堂环境或 Windows 调试使用。

## 当前推荐工具链

| 用途     | 当前工具  | 入口           |
| -------- | --------- | -------------- |
| 编译     | `sdcc`    | `task build`   |
| HEX 打包 | `packihx` | `task build`   |
| BIN 生成 | `makebin` | `task bin`     |
| 下载     | `stcgal`  | `task flash`   |
| 串口监视 | `picocom` | `task monitor` |
| 任务入口 | `go-task` | `Taskfile.yml` |

## Windows/厂商附件

| 用途           | 资料                                                                                                                    | 说明                     |
| -------------- | ----------------------------------------------------------------------------------------------------------------------- | ------------------------ |
| CH340 驱动     | [开发板USB转串口CH340驱动](../resources/attachments/2.%20开发板驱动/开发板USB转串口CH340驱动/)                          | CH340/CH341 USB 串口驱动 |
| CH340 驱动副本 | [顶层 CH340 驱动](../resources/attachments/开发板USB转串口CH340驱动/)                                                   | 可直接进入的驱动目录     |
| 驱动失败处理   | [驱动安装失败解决方法](../resources/attachments/2.%20开发板驱动/驱动安装失败解决方法/)                                  | 包含压缩包和系统驱动     |
| 推荐烧写软件   | [PZ-ISP.exe](../resources/attachments/3.%20程序烧入软件/普中科技烧写软件（推荐使用）/PZ-ISP.exe)                        | Windows GUI 烧写工具     |
| STC-ISP        | [stc-isp-15xx-v6.86L.exe](../resources/attachments/3.%20程序烧入软件/STC-ISP下载（不推荐使用）/stc-isp-15xx-v6.86L.exe) | 原资料标注为不推荐       |
| 串口助手       | [sscom32.exe](../resources/attachments/串口调试助手/sscom32.exe)                                                        | Windows 串口调试助手     |
| 51 仿真器驱动  | [setup_x64_2.8.exe](../resources/attachments/李大琳-单片机原理/5.%2051仿真器驱动的安装/setup_x64_2.8.exe)               | 课程资料中的 64 位驱动   |
| 51 仿真器驱动  | [setup_x86_2.8.exe](../resources/attachments/李大琳-单片机原理/5.%2051仿真器驱动的安装/setup_x86_2.8.exe)               | 课程资料中的 32 位驱动   |

## 驱动说明

- [普中51仿真器简介](../reference/source-documents/普中51仿真器简介.md)
- [普中51仿真器驱动安装说明手册](../reference/source-documents/普中51仿真器驱动安装说明手册.md)
- [关于51仿真器问题的解决方法](../reference/source-documents/关于51仿真器问题的解决方法.md)

## 使用建议

- 在当前 Linux 脚手架中优先使用 `stcgal` 和 `picocom`。
- Windows 工具适合教学机房、厂商软件对照或无法使用 `stcgal` 时兜底。
- `.exe`、`.rar`、`.zip` 等附件没有纳入构建流程，运行前应确认来源和安全边界。
