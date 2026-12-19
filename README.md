<div align="center">

<img src="resources/AutoHideCN.svg" width="84" alt="">

# AutoHideCN

定时隐藏 Windows 桌面图标，双击桌面空白处即可重新显示。

[![CI](https://github.com/duanap/AutoHideCN/actions/workflows/ci.yml/badge.svg)](https://github.com/duanap/AutoHideCN/actions/workflows/ci.yml)
[![MIT](https://img.shields.io/badge/License-MIT-287745?style=flat-square)](LICENSE)
![Windows 10 和 11](https://img.shields.io/badge/Windows-10%20%7C%2011-0078D4?style=flat-square)
![x64](https://img.shields.io/badge/架构-x64-555555?style=flat-square)
![原生 Win32](https://img.shields.io/badge/C11-Win32-0078D4?style=flat-square)

**[下载发行版](https://github.com/duanap/AutoHideCN/releases)**　·　[更新日志](CHANGELOG.md)　·　[反馈问题](https://github.com/duanap/AutoHideCN/issues/new/choose)

</div>

![AutoHideCN 浅色与深色设置窗口，含 GitHub 入口](docs/images/settings.png)

*设置窗口预览由当前源码模拟绘制。左侧为浅色模式，右侧为深色模式，隐藏延时为默认的 5 秒。*

## 下载与使用

适用于 Windows 10 和 11 x64。单个 EXE 即可运行，无需安装额外运行库。

1. 打开[发行页面](https://github.com/duanap/AutoHideCN/releases)，选择所需版本。标有 **Pre-release** 的版本供试用。
2. 下载 `AutoHideCN.exe` 并放到固定目录，或下载文件名含 `windows-x64` 的便携包并解压。
3. 运行程序，设置隐藏延时，点击「保存设置」。关闭窗口后程序继续在系统托盘运行。
4. 双击桌面空白处切换图标显示状态。双击托盘图标可重新打开设置。

升级时先从托盘退出旧版，保留原有 INI 文件，再替换 EXE。请勿同时运行多款桌面图标隐藏工具。

## 功能

| 功能 | 使用方式 |
| --- | --- |
| 自动隐藏 | 延时可设为 1～10800 秒，图标重新显示后重新计时 |
| 双击切换 | 可单独开关，点击图标、任务栏或其他窗口不会触发 |
| 托盘菜单 | 手动显示或隐藏图标、暂停或恢复倒计时、退出程序 |
| 启动与窗口 | 可选开机启动、启动后隐藏至托盘和设置窗口置顶 |
| 界面 | 跟随 Windows 应用颜色模式，支持高 DPI 缩放 |

## 常见问题

**为什么任务栏是蓝色显示器，下载的文件却还是绿色图标？**

请先解压便携包，查看其中的 `AutoHideCN.exe`。ZIP 外观由系统或解压软件决定。若 EXE 仍显示旧图标，先将它复制到新建的空目录，比较两个位置的图标。若新位置显示蓝色，请检查旧快捷方式的目标路径，并重新创建快捷方式。只需查看文件，无需同时启动两份程序。

**如何临时保持图标可见？**

右键托盘图标，选择「暂停自动隐藏」。若图标已经隐藏，再选择「显示桌面图标」。保存设置或重启程序后会恢复配置中的计时规则。

**为什么双击没有反应？**

请确认已启用双击切换并保存，双击的位置没有图标或快捷方式。若系统关闭了桌面图标显示，请在桌面右键菜单中勾选「查看 → 显示桌面图标」。

**如何退出或卸载？**

在托盘菜单选择「退出程序」。程序只恢复由自己隐藏的图标。若程序曾被强制结束，可在桌面右键菜单中恢复图标。卸载前请先取消开机启动并保存，退出后删除程序及不再需要的[配置文件](docs/configuration.md)。

## 开发与验证

采用 C11 和原生 Win32 API，使用 GDI 绘制设置界面。项目独立实现，不包含 SoftwareOK 原版代码或资源。

- [源码结构](docs/architecture.md) · [目录与构建](docs/build.md)
- [配置与升级](docs/configuration.md)
- [测试方法](docs/testing.md) · [历史验证记录](docs/test-results.md)

## 许可

AutoHideCN 使用 [MIT 许可证](LICENSE)。发布副本或实质性部分时，请保留版权和许可声明。GitHub 标识来自 [Octicons](https://github.com/primer/octicons)，其[许可声明](licenses/Octicons-MIT.txt)单独保留。
