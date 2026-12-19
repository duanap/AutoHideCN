/*
 * AutoHideCN - simplified Chinese desktop icon auto-hide utility.
 * Native DPI-aware settings with light and dark system themes.
 * Pure Win32 / no CRT build for a portable Windows x64 EXE.
 * Independent implementation; no original SoftwareOK code or resources.
 * Compiles with clang -target x86_64-pc-windows-msvc and lld-link.
 */

/* Production unity build: private linkage, no runtime or link-time optimizer required. */
#define AUTOHIDE_UNITY
#include "state.c"
#include "core/text.c"
#include "core/config.c"
#include "core/explorer.c"
#include "core/timer.c"
#include "core/desktop.c"
#include "core/mouse.c"
#include "ui/tray.c"
#include "ui/controls.c"
#include "ui/drawing.c"
#include "ui/theme.c"
#include "ui/paint.c"
#include "core/validation.c"
#include "ui/settings.c"
#include "window.c"
#include "main.c"
#include "platform/runtime.c"
