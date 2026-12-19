#ifndef AUTOHIDECN_APP_H
#define AUTOHIDECN_APP_H

#include "platform/win32.h"

/* One translation unit for the portable EXE. Separate builds validate each interface. */
#ifdef AUTOHIDE_UNITY
#define APP_INTERNAL static
#else
#define APP_INTERNAL
#endif

enum {
  ID_ENABLED=101, ID_SECONDS, ID_DBLCLICK,
  ID_STARTUP, ID_MINIMIZED, ID_TOPMOST,
  ID_APPLY, ID_GITHUB,
  ID_TRAY_OPEN=300, ID_TRAY_HIDE, ID_TRAY_SHOW, ID_TRAY_PAUSE, ID_TRAY_EXIT
};
enum { MSG_TRAY=WM_APP+1, MSG_MOUSE=WM_APP+2, MSG_SHOW=WM_APP+3, MSG_DESKTOP=WM_APP+4,
       TIMER_HIDE=1, TIMER_RECOVER=2, TIMER_NOTICE=3, TIMER_TRAY=4, TIMER_TOGGLE=5 };

#ifndef AUTOHIDE_UNITY
extern const WCHAR app_name[];
extern const WCHAR window_class[];
extern const WCHAR config_section[];
extern const WCHAR run_path[];
extern const WCHAR run_name[];
extern HINSTANCE instance;
extern HANDLE mutex;
extern HWND main_window, desktop_list, desktop_root, desktop_view, seconds_edit, save_button, github_button;
extern HWND enabled_switch, dblclick_switch;
extern HWND startup_switch, minimized_switch, topmost_switch;
extern HHOOK mouse_hook;
extern HICON app_icon;
extern HFONT regular_font,section_font,small_font,button_font;
extern HBRUSH edit_brush;
extern WNDPROC button_proc,edit_proc;
extern BOOL ui_check_state[256],ui_hover[256];
extern HANDLE visibility_hook,desktop_process;
extern PVOID remote_hit;
extern BOOL remote_timeout,paused,tray_registered,shutting_down;
extern UINT taskbar_created, dpi;
extern WCHAR ini_file[1024];
extern BOOL enabled,double_click_toggle;
extern BOOL start_minimized,always_on_top;
extern BOOL hidden,owned_hidden,known_desktop;
extern ULONGLONG last_reveal;
extern WCHAR ui_notice[120];
extern BOOL notice_error;
extern BOOL click_pending,click_released,click_burst,click_ready,left_down;
extern BOOL toggle_pending,toggle_show;
extern HWND toggle_list;
extern POINT toggle_point;
extern DWORD click_time;
extern POINT click_point;
extern int seconds;
#endif

#endif
