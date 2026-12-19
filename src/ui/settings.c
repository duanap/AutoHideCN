#include "settings.h"
#include "../core/config.h"
#include "../core/validation.h"
#include "../core/desktop.h"
#include "../core/mouse.h"
#include "../core/text.h"
#include "../core/timer.h"
#include "controls.h"
#include "theme.h"

APP_INTERNAL void create_fonts(void) {
  if(regular_font)DeleteObject((HGDIOBJ)regular_font);
  if(small_font)DeleteObject((HGDIOBJ)small_font);
  if(section_font)DeleteObject((HGDIOBJ)section_font);
  if(button_font)DeleteObject((HGDIOBJ)button_font);
  regular_font=CreateFontW(-MulDiv(10,(int)dpi,72),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,FF_SWISS,L"Microsoft YaHei UI");
  small_font=CreateFontW(-MulDiv(9,(int)dpi,72),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,FF_SWISS,L"Microsoft YaHei UI");
  section_font=CreateFontW(-MulDiv(11,(int)dpi,72),0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,FF_SWISS,L"Microsoft YaHei UI");
  button_font=CreateFontW(-MulDiv(10,(int)dpi,72),0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,FF_SWISS,L"Microsoft YaHei UI");

}
static void move_control(HWND control_window,int x,int y,int width,int height) {
  SetWindowPos(control_window,0,scale(x),scale(y),scale(width),scale(height),0x4u|SWP_NOACTIVATE);
  SendMessageW(control_window,WM_SETFONT,(WPARAM)(UINT_PTR)regular_font,TRUE);
}
APP_INTERNAL void layout_ui(void) {
  move_control(enabled_switch,24,45,372,42);
  move_control(seconds_edit,282,105,76,20);
  move_control(dblclick_switch,24,141,372,42);
  move_control(startup_switch,24,237,372,42);
  move_control(minimized_switch,24,285,372,42);
  move_control(topmost_switch,24,333,372,42);
  move_control(github_button,208,413,84,34);
  move_control(save_button,300,413,104,34);
  InvalidateRect(main_window,0,TRUE);
}
APP_INTERNAL void create_ui(void) {
  WCHAR number[24];create_fonts();apply_theme(main_window);
  enabled_switch=control(L"BUTTON",L"自动隐藏桌面图标",BS_OWNERDRAW|WS_TABSTOP,24,45,372,42,ID_ENABLED,0);
  seconds_edit=control(L"EDIT",L"",WS_TABSTOP|ES_CENTER|ES_NUMBER|ES_AUTOHSCROLL,282,105,76,20,ID_SECONDS,0);
  edit_proc=(WNDPROC)(UINT_PTR)SetWindowLongPtrW(seconds_edit,GWLP_WNDPROC,(LONGLONG)(UINT_PTR)number_proc);
  SendMessageW(seconds_edit,EM_SETLIMITTEXT,5,0);
  wnum(number,COUNT(number),(unsigned)seconds);SetWindowTextW(seconds_edit,number);
  dblclick_switch=control(L"BUTTON",L"双击桌面空白处切换显示",BS_OWNERDRAW|WS_TABSTOP,24,141,372,42,ID_DBLCLICK,0);
  startup_switch=control(L"BUTTON",L"开机自动启动",BS_OWNERDRAW|WS_TABSTOP,24,237,372,42,ID_STARTUP,0);
  minimized_switch=control(L"BUTTON",L"启动后隐藏至托盘",BS_OWNERDRAW|WS_TABSTOP,24,285,372,42,ID_MINIMIZED,0);
  topmost_switch=control(L"BUTTON",L"设置窗口置顶",BS_OWNERDRAW|WS_TABSTOP,24,333,372,42,ID_TOPMOST,0);
  github_button=control(L"BUTTON",L"GitHub",BS_OWNERDRAW|WS_TABSTOP,208,413,84,34,ID_GITHUB,0);
  save_button=control(L"BUTTON",L"保存设置",BS_OWNERDRAW|WS_TABSTOP,300,413,104,34,ID_APPLY,0);

  checked(enabled_switch,enabled);
  checked(dblclick_switch,double_click_toggle);
  checked(startup_switch,startup_enabled());
  checked(minimized_switch,start_minimized);
  checked(topmost_switch,always_on_top);
}

APP_INTERNAL void notice(LPCWSTR text,BOOL error) {
  wcopy(ui_notice,COUNT(ui_notice),text);notice_error=error;
  SetTimer(main_window,TIMER_NOTICE,error?6000:2400,0);InvalidateRect(main_window,0,FALSE);
}
APP_INTERNAL BOOL apply_settings(void) {
  WCHAR text[64];static WCHAR fallback[1024],target[1024];int n;BOOL wanted_startup,old_startup,saved;
  GetWindowTextW(seconds_edit,text,COUNT(text));n=parse_seconds(text);
  if(n<1){notice(text[0]?L"请输入 1～10800 之间的整数秒数":L"请输入隐藏时间（1～10800 秒）",1);
    SetFocus(seconds_edit);SendMessageW(seconds_edit,EM_SETSEL,0,-1);return 0;}
  wanted_startup=ischecked(startup_switch);old_startup=startup_enabled();
  if(!set_startup(wanted_startup)){
    notice(L"无法修改开机自启设置，请重试",1);return 0;
  }
  wcopy(target,COUNT(target),ini_file);
  saved=write_settings_at(target,n,ischecked(enabled_switch),ischecked(dblclick_switch),ischecked(minimized_switch),ischecked(topmost_switch));
  if(!saved){
    appdata_file(fallback,COUNT(fallback),1);
    if(!weq(target,fallback)){
      saved=write_settings_from(fallback,ini_file,n,ischecked(enabled_switch),ischecked(dblclick_switch),ischecked(minimized_switch),ischecked(topmost_switch));
      if(saved){wcopy(target,COUNT(target),fallback);}
    }
  }
  if(!saved){
    if(!set_startup(old_startup))notice(L"保存失败，开机自启恢复失败，请检查",1);
    else notice(L"配置保存失败，请检查目录写入权限",1);
    return 0;
  }
  wcopy(ini_file,COUNT(ini_file),target);
  seconds=n;enabled=ischecked(enabled_switch);double_click_toggle=ischecked(dblclick_switch);
  start_minimized=ischecked(minimized_switch);always_on_top=ischecked(topmost_switch);
  SetWindowPos(main_window,always_on_top?HWND_TOPMOST:HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
  paused=0;refresh_desktop();last_reveal=GetTickCount64();restart_countdown();sync_mouse_hook();
  notice(mouse_hook || !double_click_toggle?L"设置已保存":L"已保存，但双击监听失败",!mouse_hook && double_click_toggle);
  return 1;
}
