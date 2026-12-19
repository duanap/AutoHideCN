# 测试方法

## 版本与打包

运行 `python3 tests/version_test.py` 检查版本格式、Windows 字段范围和排序。按[构建说明](build.md)编译并打包后，在 dist 目录中用 `sha256sum -c SHA256SUMS.txt` 核对文件。

## Windows 实机回归

需要可交互的 Windows 桌面、WSL Debian、Clang、lld-link、Python 3.9+ 和 x86_64-w64-mingw32-gcc。先退出当前程序和其他图标管理工具。在仓库根目录执行以下命令。

```powershell
powershell -ExecutionPolicy Bypass -File .\\tests\\run-windows.ps1
```

脚本会重新构建，进行静态分析、核心逻辑、实际桌面及 DPI 布局测试。测试期间会临时改变桌面图标和启动项状态。结束后确认原有状态已恢复。详细输出在 build 目录。

另需手动验证真实鼠标双击、切换系统主题、打开 GitHub、跨屏缩放和 Explorer 重启。模拟消息无法覆盖这些操作的全部过程。

[按版本查看历史结果和限制](test-results.md)
