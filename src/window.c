#include "window.h"
#include "core/desktop.h"
#include "core/explorer.h"
#include "core/mouse.h"
#include "core/timer.h"
#include "ui/controls.h"
#include "ui/paint.h"
#include "ui/settings.h"
#include "ui/theme.h"
#include "ui/tray.h"

APP_INTERNAL LRESULT window_proc(HWND window,UINT msg,WPARAM wp,LPARAM lp) {
  if(taskbar_created && msg==taskbar_created){
    tray_registered=0;tray_add();refresh_desktop();return 0;
  }
  switch(msg){
    case 0x001Au: /* WM_SETTINGCHANGE */
    case 0x031Au: /* WM_THEMECHANGED */
      if(main_window)apply_theme(window);
      return DefWindowProcW(window,msg,wp,lp);
    case WM_CREATE:
      main_window=window;
      {typedef UINT (*WINDOW_DPI)(HWND);
        WINDOW_DPI get_dpi=(WINDOW_DPI)GetProcAddress(GetModuleHandleW(L"user32.dll"),"GetDpiForWindow");
        if(get_dpi)dpi=get_dpi(window);}
      create_ui();tray_add();
      /* Slow fallback also covers a missing accessibility event / shell restart. */
      SetTimer(window,TIMER_RECOVER,5000,0);
      sync_mouse_hook();refresh_desktop();return 0;
    case WM_ERASEBKGND:return TRUE;
    case WM_PAINT:{PAINTSTRUCT ps={0};HDC dc=BeginPaint(window,&ps);if(dc)paint_layout(dc);EndPaint(window,&ps);return 0;}
    case WM_DRAWITEM:{const DRAWITEMSTRUCT* di=(const DRAWITEMSTRUCT*)(UINT_PTR)lp;
      if(!di)return 0;
      if(is_switch_id((int)di->CtlID)){paint_switch(di);return TRUE;}
      if(di->CtlID==ID_GITHUB){paint_github(di);return TRUE;}
      if(di->CtlID==ID_APPLY){ paint_action_button(di); return TRUE; } return 0;}
    case WM_COMMAND:{
      int id=LOWORD(wp),code=(int)((UINT_PTR)wp>>16);
      if(id==ID_SECONDS && (code==EN_SETFOCUS || code==EN_KILLFOCUS)){InvalidateRect(window,0,FALSE);return 0;}
      if(is_switch_id(id) && code==BN_CLICKED){
        HWND box=(HWND)(UINT_PTR)lp;checked(box,!ischecked(box));
        return 0;
      }
      switch(id){
        case ID_TRAY_HIDE:
          if(!set_icons_visible(0))MessageBoxW(window,L"隐藏失败：未找到可控制的桌面图标。",app_name,MB_OK|MB_ICONWARNING);
          return 0;
        case ID_TRAY_SHOW:
          if(!set_icons_visible(1))MessageBoxW(window,L"显示失败：请确认系统已开启“显示桌面图标”。",app_name,MB_OK|MB_ICONWARNING);
          return 0;
        case ID_GITHUB:
          if(code==BN_CLICKED && (INT_PTR)ShellExecuteW(window,L"open",
              L"https://github.com/duanap/AutoHideCN",0,0,SW_SHOWNORMAL)<=32)
            notice(L"无法打开 GitHub，请检查默认浏览器",1);
          return 0;
        case ID_APPLY:
          apply_settings();
          return 0;
        case ID_TRAY_OPEN:show_main();return 0;
        case ID_TRAY_PAUSE:
          paused=!paused;refresh_desktop();last_reveal=GetTickCount64();restart_countdown();return 0;
        case ID_TRAY_EXIT:DestroyWindow(window);return 0;
      }return 0;
    }
    case MSG_MOUSE:on_mouse(wp,lp);return 0;
    case MSG_DESKTOP:refresh_desktop();return 0;
    case MSG_SHOW:show_main();return 0;
    case MSG_TRAY:
      if(LOWORD(lp)==WM_LBUTTONDBLCLK || LOWORD(lp)==NIN_SELECT)show_main();
      else if(LOWORD(lp)==WM_CONTEXTMENU || LOWORD(lp)==WM_RBUTTONUP)tray_menu();
      return 0;
    case WM_TIMER:
      if(wp==TIMER_TOGGLE)finish_toggle();
      else if(wp==TIMER_HIDE){
        KillTimer(window,TIMER_HIDE);refresh_desktop();
        if(enabled && !paused && !toggle_pending && known_desktop && !hidden && !system_icons_disabled()){
          if(GetTickCount64()-last_reveal >= (ULONGLONG)(UINT)seconds*1000u){
            if(!set_icons_visible(0))notice(L"未能隐藏桌面图标，请稍后重试",1);
          }else restart_countdown();
        }
      }else if(wp==TIMER_RECOVER)refresh_desktop();
      else if(wp==TIMER_TRAY)tray_add();
      else if(wp==TIMER_NOTICE){KillTimer(window,TIMER_NOTICE);ui_notice[0]=0;InvalidateRect(window,0,FALSE);}
      return 0;
    case WM_CTLCOLOREDIT:
      SetBkColor((HDC)(UINT_PTR)wp,colors.panel);SetTextColor((HDC)(UINT_PTR)wp,colors.ink);
      return (LRESULT)(UINT_PTR)edit_brush;
    case WM_DPICHANGED:{
      RECT *bounds=(RECT*)(UINT_PTR)lp;dpi=LOWORD(wp);create_fonts();layout_ui();
      SetWindowPos(window,0,bounds->left,bounds->top,bounds->right-bounds->left,bounds->bottom-bounds->top,0x4u|SWP_NOACTIVATE);
      return 0;}
    case WM_CLOSE:
      if(!tray_registered)notice(L"托盘暂不可用，请稍后再关闭窗口",1);
      else ShowWindow(window,SW_HIDE);
      return 0;
    case WM_QUERYENDSESSION:return TRUE;
    case WM_ENDSESSION:if(wp){shutting_down=1;restore_desktop();}return 0;
    case WM_DESTROY:
      shutting_down=1;
      KillTimer(window,TIMER_HIDE);KillTimer(window,TIMER_RECOVER);KillTimer(window,TIMER_NOTICE);KillTimer(window,TIMER_TRAY);
      KillTimer(window,TIMER_TOGGLE);toggle_pending=0;
      if(mouse_hook){UnhookWindowsHookEx(mouse_hook);mouse_hook=0;}
      if(visibility_hook){UnhookWinEvent(visibility_hook);visibility_hook=0;}
      restore_desktop();tray_delete();
      if(remote_hit && !remote_timeout)VirtualFreeEx(desktop_process,remote_hit,0,MEM_RELEASE);
      if(desktop_process)CloseHandle(desktop_process);
      if(regular_font)DeleteObject((HGDIOBJ)regular_font);
      if(section_font)DeleteObject((HGDIOBJ)section_font);
      if(small_font)DeleteObject((HGDIOBJ)small_font);
      if(button_font)DeleteObject((HGDIOBJ)button_font);
      if(edit_brush)DeleteObject((HGDIOBJ)edit_brush);
      PostQuitMessage(0);return 0;
  }
  return DefWindowProcW(window,msg,wp,lp);
}
