# OS Course Design - MIT xv6 Labs 2021

本仓库用于 2026 年操作系统课程设计，基于 MIT 6.S081 Fall 2021 的
`xv6-labs-2021`，目标是完成全部 RISC-V xv6 Labs，并记录清晰、可复现的
实验实现与 Git 历史。

## 项目信息

- 技术基线：MIT 6.S081 Fall 2021 / xv6-labs-2021
- 架构：RISC-V
- 开发环境：Windows 11 + WSL 2 + Ubuntu 22.04 LTS
- 个人仓库：https://github.com/Leoyyc1121/os-course-design-xv6-2026
- MIT 上游：git://g.csail.mit.edu/xv6-labs-2021
- 当前实验分支：`util`

## 实验进度

| 序号 | 实验 | 分支 | 状态 |
|---:|---|---|---|
| 1 | Utilities | `util` | 已完成（100/100） |
| 2 | System calls | `syscall` | 待开始 |
| 3 | Page tables | `pgtbl` | 待开始 |
| 4 | Traps | `traps` | 待开始 |
| 5 | Copy-on-write | `cow` | 待开始 |
| 6 | Multithreading | `thread` | 待开始 |
| 7 | Network driver | `net` | 待开始 |
| 8 | Lock | `lock` | 待开始 |
| 9 | File system | `fs` | 待开始 |
| 10 | mmap | `mmap` | 待开始 |

## Utilities 完成内容

| 小题 | 功能 | 提交 |
|---|---|---|
| `sleep` | 调用已有系统调用，按指定 tick 阻塞进程 | `82579cd` |
| `pingpong` | 使用两个管道实现父子进程双向通信 | `886be92` |
| `primes` | 使用递归进程管道实现并发素数筛 | `837d9b6` |
| `find` | 递归遍历 xv6 目录树并按名称查找 | `342639e` |
| `xargs` | 将标准输入逐行转换为 `exec` 参数 | `63a2b74` |

MIT 官方测试结果：

```text
Score: 100/100
```

## 构建与测试

安装 RISC-V GCC、QEMU 和 GNU Make 后，在 WSL 中运行：

```bash
make qemu
```

退出 QEMU：先按 `Ctrl+A`，松开后按 `X`。

运行当前 Lab 的完整测试：

```bash
make grade
```

## 分支与远程仓库

- `origin`：个人课程设计仓库，用于保存个人实验提交。
- `upstream`：MIT 原始实验仓库，用作各 Lab 的代码基线。
- 每个小题完成后先运行定向测试，再创建独立 Git 提交。
- 每个 Lab 完成后运行 `make grade`，通过后同步到个人仓库。
