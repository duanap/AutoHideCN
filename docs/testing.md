# 测试方法

## 自动检查

推送到 main 或提交拉取请求会触发 CI，也可在 Actions 中手动运行。发行流程复用同一套检查，成功后传递原始构建产物。普通 CI 只有仓库读取权限。

Linux 或 WSL 下使用 GCC、Python 3.9+ 和 GNU binutils 执行以下步骤。生产构建还需要 Clang 和 lld-link。

```sh
sh tests/run-portable.sh
sh scripts/build-linux.sh
python3 scripts/release.py
python3 tests/check_artifacts.py
```

便携测试直接调用生产代码的秒数解析、双击状态机和布局函数，用模拟系统参数检查 96、120、144、168、192 DPI 下的八个控件。测试宿主不会链接到发行 EXE。CI 还会静态分析源码，检查 Windows x64 GUI 文件不超过 100 KiB、导入库与 imports 目录一致性、版本及清单资源、许可证和 SHA-256，再解压源码包独立编译并运行便携测试。

## 版本与打包

运行 `python3 tests/version_test.py` 检查版本格式、Windows 字段范围和排序。按[构建说明](build.md)编译并打包后，在 dist 目录中用 `sha256sum -c SHA256SUMS.txt` 核对文件。

## Windows 实机回归

需要可交互的 Windows 桌面、WSL Debian、Clang、lld-link、Python 3.9+ 和 x86_64-w64-mingw32-gcc。先退出当前程序和其他图标管理工具。在仓库根目录执行以下命令。

```powershell
powershell -ExecutionPolicy Bypass -File .\tests\run-windows.ps1
```

脚本会重新构建，进行静态分析、核心逻辑、实际桌面及 DPI 布局测试。测试期间会临时改变桌面图标和启动项状态。结束后确认原有状态已恢复。详细输出在 build 目录。

另需手动验证真实鼠标双击、切换系统主题、打开 GitHub、跨屏缩放和 Explorer 重启。模拟消息无法覆盖这些操作的全部过程。

[按版本查看历史结果和限制](test-results.md)
