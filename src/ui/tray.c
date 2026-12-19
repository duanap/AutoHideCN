#include "tray.h"
#include "../core/text.h"

APP_INTERNAL void tray_add(void) {
  NOTIFYICONDATAW n={0};n.cbSize=sizeof(n);n.hWnd=main_window;n.uID=1;
  n.uFlags=NIF_ICON|NIF_MESSAGE|NIF_TIP;n.uCallbackMessage=MSG_TRAY;n.hIcon=app_icon;
  wcopy(n.szTip,COUNT(n.szTip),app_name);tray_registered=Shell_NotifyIconW(NIM_ADD,&n);
  if(!tray_registered)tray_registered=Shell_NotifyIconW(NIM_MODIFY,&n);
  if(tray_registered){n.uVersion=NOTIFYICON_VERSION_4;Shell_NotifyIconW(NIM_SETVERSION,&n);KillTimer(main_window,TIMER_TRAY);}
  else SetTimer(main_window,TIMER_TRAY,2000,0);
}
APP_INTERNAL void tray_delete(void) {
  NOTIFYICONDATAW n={0};n.cbSize=sizeof(n);n.hWnd=main_window;n.uID=1;
  Shell_NotifyIconW(NIM_DELETE,&n);
}
APP_INTERNAL void show_main(void) {ShowWindow(main_window,SW_SHOWNORMAL);SetForegroundWindow(main_window);SetFocus(enabled_switch);}
APP_INTERNAL void tray_menu(void) {
  HMENU m=CreatePopupMenu();UINT id;POINT p={0};if(!m)return;
  AppendMenuW(m,MF_STRING,ID_TRAY_OPEN,L"打开设置");AppendMenuW(m,MF_SEPARATOR,0,0);
  AppendMenuW(m,MF_STRING,ID_TRAY_SHOW,L"显示桌面图标");
  AppendMenuW(m,MF_STRING,ID_TRAY_HIDE,L"隐藏桌面图标");
  AppendMenuW(m,MF_STRING,ID_TRAY_PAUSE,paused?L"恢复自动隐藏":L"暂停自动隐藏");
  AppendMenuW(m,MF_SEPARATOR,0,0);
  AppendMenuW(m,MF_STRING,ID_TRAY_EXIT,L"退出程序");
  GetCursorPos(&p);SetForegroundWindow(main_window);
  id=TrackPopupMenu(m,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON,p.x,p.y,0,main_window,0);
  DestroyMenu(m);
  if(id)SendMessageW(main_window,WM_COMMAND,(WPARAM)id,0);
  PostMessageW(main_window,WM_NULL,0,0);
}
