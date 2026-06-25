# STC 8051 文档库

这个目录是项目的 Markdown 文档入口，覆盖环境上手、脚手架架构、实验资料、硬件连接、工具驱动和课程参考。配套资料包、视频、软件安装包、图片、Keil 工程和 HEX 等集中放在 [resources/attachments/](resources/attachments/)。

## 快速入口

| 主题                 | 文档                                                                 |
| -------------------- | -------------------------------------------------------------------- |
| 环境上手             | [getting-started.md](getting-started.md)                             |
| 脚手架架构           | [architecture.md](architecture.md)                                   |
| 编译、下载、串口监视 | [workflows/build-flash-monitor.md](workflows/build-flash-monitor.md) |
| 硬件连接             | [hardware/README.md](hardware/README.md)                             |
| 实验资料             | [experiments/README.md](experiments/README.md)                       |
| 开发板驱动和工具     | [tools/README.md](tools/README.md)                                   |
| 课程参考资料         | [reference/README.md](reference/README.md)                           |
| 附件资源和清单       | [resources/README.md](resources/README.md)                           |
| 文档维护约定         | [conventions.md](conventions.md)                                     |

## 文档库分层

| 层级                          | 用途                                           |
| ----------------------------- | ---------------------------------------------- |
| `docs/*.md`                   | 面向项目使用者的主入口和架构说明               |
| `docs/experiments/`           | 实验例程、接线图、示例代码、资料包索引         |
| `docs/tools/`                 | 驱动、烧录、串口调试和跨平台工具说明           |
| `docs/reference/`             | 实验说明、课件、视频和课程资料入口             |
| `docs/resources/attachments/` | 资料包、视频、工具、图片、Keil 工程和 HEX 附件 |
| `docs/resources/inventory.md` | 按当前文件树生成的完整附件清单                 |

## 与当前脚手架的关系

当前仓库不是文档站脚手架，而是基于 `devenv`、`uv`、`Taskfile.yml` 和 `sdcc` 的 STC/8051 开发脚手架。文档库因此保持为纯 Markdown：

- 不额外引入 Node 项目、MkDocs 或静态站点生成器。
- 命令入口沿用 `task`，文档格式化通过 `task docs:format`，文档检查通过 `task docs:check`。
- 实验资料以 Markdown 索引和源码附录为主，当前可编译项目仍以 `src/` 和 `Taskfile.yml` 为准。
