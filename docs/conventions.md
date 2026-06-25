# 文档维护约定

## 文件组织

- 面向阅读的说明页使用 Markdown。
- 附件资源保存在 `docs/resources/attachments/`。
- 实验说明和课程文档放在 `docs/reference/source-documents/`。
- 实验相关内容优先放在 `docs/experiments/`。
- 工具、驱动和烧录软件说明放在 `docs/tools/`。

## 链接写法

- 链接附件时使用相对路径。
- 路径包含空格时，可以使用 `%20` 或尖括号形式。
- 新增附件后同步更新相关索引页，并运行：

```sh
task docs:check
```

## 实验迁移到当前脚手架

1. 先阅读实验说明、接线图和源码附录。
2. 把必要源码迁移到 `src/` 或新的源码目录。
3. 修正 Keil C51 与 SDCC 的语法差异。
4. 用 `task build` 验证编译。
5. 用 `task flash` 和 `task monitor` 验证硬件行为。

## 文档格式

新增资料优先写成 Markdown，并在提交前运行 Prettier：

```sh
task docs:format
task docs:format:check
```

需要整理外部文档时，可以通过 Nix 临时运行 pandoc：

```sh
nix run nixpkgs#pandoc -- input.docx -t gfm --wrap=none -o output.md
```
