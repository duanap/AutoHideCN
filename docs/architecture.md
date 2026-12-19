# 源码结构

[编译入口](../src/AutoHideCN_native.c)列出发布版使用的实现文件。Linux 和 Windows 构建脚本都只编译这个入口，便于编译器跨模块内联、移除未使用代码。交付物仍是单个原生 Win32 EXE。

## 功能分布

| 目录或文件 | 负责的行为 |
| --- | --- |
| `src/main.c`、`src/window.c` | 单实例、启动、消息分派、会话结束与退出清理 |
| `src/app.h`、`src/state.c` | 消息和控件编号、共享状态的声明与一次性初始化 |
| `src/core/config.c` | INI 查找、读写、回退和开机启动注册表项 |
| `src/core/text.c`、`validation.c` | 宽字符串操作、秒数解析和数字输入检查 |
| `src/core/explorer.c`、`desktop.c` | 桌面窗口定位、可见性通知、空白区域命中与图标恢复 |
| `src/core/mouse.c`、`timer.c` | 鼠标钩子、双击判定、延迟切换和自动隐藏倒计时 |
| `src/ui/settings.c`、`controls.c` | 窗口布局、设置提交、输入和焦点处理 |
| `src/ui/theme.c`、`drawing.c`、`paint.c` | 主题、GDI 绘制、开关和按钮外观 |
| `src/ui/tray.c` | 托盘图标及菜单 |
| `src/platform/win32.h`、`runtime.c` | 系统 API 与类型声明、无 CRT 构建所需的清零函数 |

## 修改约定

- 在所属模块的头文件中声明跨模块接口，使用 `APP_INTERNAL`。仅在本文件使用的辅助函数标记为 `static`。
- 实现文件直接包含所需的头文件。仅编译入口包含其他 C 文件。单编译单元模式下内部接口为静态链接，独立构建时由链接器解析。
- 新增实现文件时同步更新编译入口。共享状态的定义放在 `state.c`，独立编译所需声明放在 `app.h`。避免在头文件里重复分配状态。
- 从项目根目录运行 `sh tests/run-portable.sh` 检查两种构建方式。打包脚本递归收集源码与头文件，校验脚本逐文件比较原始内容。

详见[构建说明](build.md)和[测试方法](testing.md)。
