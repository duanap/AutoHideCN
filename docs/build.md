# 构建与打包

所有命令均从仓库根目录执行。程序按模块维护，发布时由一个编译入口生成单个 EXE，无需额外运行库。详见[源码结构](architecture.md)。

| 路径 | 内容 |
| --- | --- |
| `src/` | 原生 Win32 主程序 |
| `resources/` | SVG、ICO 和 Windows 清单模板 |
| `imports/` | 交叉构建使用的系统 DLL 导入定义 |
| `scripts/` | 构建、资源生成、版本解析和发行打包 |
| `tests/` | 核心逻辑、布局与 Windows 生命周期测试 |
| `docs/`、`licenses/` | 使用文档、预览图和第三方声明 |

## 编译

- Linux 或 WSL 安装 Clang、lld-link、Python 3.9+，执行 `sh scripts/build-linux.sh`。
- Windows 安装 Python 3.9+ 和 Visual Studio C++ 工具，在 x64 Native Tools 命令提示符执行 `scripts\build-windows.cmd`。

两条路径都生成根目录下的 `AutoHideCN.exe`。清单、资源和对象文件位于 `build/`。更新 SVG 后用 Inkscape 1.x 和 `python3 scripts/make_icon.py` 重建 ICO。正常编译直接使用仓库内的 ICO。

## 版本和发行

[VERSION](../VERSION) 只写一行 `X.Y.Z` 或 `X.Y.Z-rc.N`。数字字段最大 65535，候选版序号为 1～65534，正式版的第四段取 65535，使其排序高于同版本候选版。

发布前在[更新日志](../CHANGELOG.md)中将待发布内容归入对应的 `## X.Y.Z - YYYY-MM-DD` 标题。候选版的标题也要带上 `-rc.N`。更新版本后重新编译，再运行 `python3 scripts/release.py`。输出位于 `dist/`。

推送到 main 且 VERSION 发生变化时，发行工作流调用 CI 构建和测试，校验通过后使用同一份产物及对应的中文更新记录发布。也可手动触发。已有标签不会被覆盖。仅修改工作流或整理文档不会发布新版本。
