#include "app.h"
#include "core/config.h"
#include "ui/controls.h"
#include "window.h"

void Entry(void) {
  WNDCLASSEXW c={0};RECT r={0};MSG m={0};DWORD last_error;
  HWND window;int x,y,w,h;DWORD style=WS_CLIPCHILDREN|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
  instance=(HINSTANCE)GetModuleHandleW(0);
  mutex=CreateMutexW(0,0,L"Local\\AutoHideCN_v1_SingleInstance");
  last_error=GetLastError();
  if(mutex && last_error==ERROR_ALREADY_EXISTS){
    HWND existing=FindWindowW(window_class,0);
    if(existing)PostMessageW(existing,MSG_SHOW,0,0);
    CloseHandle(mutex);ExitProcess(0);
  }
  if(!mutex){MessageBoxW(0,L"无法创建程序互斥锁，请稍后重试。",app_name,MB_OK|MB_ICONWARNING);ExitProcess(1);}
  {typedef BOOL (*DPI_CONTEXT)(HANDLE);
    DPI_CONTEXT set_context=(DPI_CONTEXT)GetProcAddress(GetModuleHandleW(L"user32.dll"),"SetProcessDpiAwarenessContext");
    if(set_context)set_context((HANDLE)(INT_PTR)-4);else SetProcessDPIAware();}
  {HDC screen=GetDC(0);if(screen){dpi=(UINT)GetDeviceCaps(screen,LOGPIXELSX);ReleaseDC(0,screen);}if(dpi<96 || dpi>480)dpi=96;}
  {typedef UINT (*SYSTEM_DPI)(void);
    SYSTEM_DPI get_dpi=(SYSTEM_DPI)GetProcAddress(GetModuleHandleW(L"user32.dll"),"GetDpiForSystem");
    if(get_dpi)dpi=get_dpi();}
  load_settings();taskbar_created=RegisterWindowMessageW(L"TaskbarCreated");
  app_icon=LoadIconW(instance,(LPCWSTR)(UINT_PTR)1);
  if(!app_icon)app_icon=LoadIconW(0,IDI_APPLICATION);
  c.cbSize=sizeof(c);c.hInstance=instance;c.lpfnWndProc=window_proc;
  c.lpszClassName=window_class;c.hCursor=LoadCursorW(0,IDC_ARROW);
  c.hIcon=app_icon;c.hIconSm=app_icon;c.hbrBackground=(HBRUSH)(UINT_PTR)(COLOR_WINDOW+1);
  if(!RegisterClassExW(&c)){if(mutex)CloseHandle(mutex);ExitProcess(1);}
  r.right=scale(420);r.bottom=scale(464);
  {typedef BOOL (*ADJUST_DPI)(RECT*,DWORD,BOOL,DWORD,UINT);
    ADJUST_DPI adjust=(ADJUST_DPI)GetProcAddress(GetModuleHandleW(L"user32.dll"),"AdjustWindowRectExForDpi");
    if(adjust)adjust(&r,style,0,0,dpi);else AdjustWindowRectEx(&r,style,0,0);}
  w=r.right-r.left;h=r.bottom-r.top;
  x=(GetSystemMetrics(SM_CXSCREEN)-w)/2;y=(GetSystemMetrics(SM_CYSCREEN)-h)/2;
  window=CreateWindowExW(0,window_class,L"AutoHideCN",style,x,y,w,h,0,0,instance,0);
  if(!window){if(mutex)CloseHandle(mutex);ExitProcess(1);}

  SetWindowPos(window,always_on_top?HWND_TOPMOST:HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
  if(!start_minimized || !tray_registered){ShowWindow(window,SW_SHOWNORMAL);UpdateWindow(window);SetFocus(enabled_switch);}
  while(GetMessageW(&m,0,0,0)>0){
    if(m.message==WM_KEYDOWN && m.wParam==13){
      if(GetFocus()==github_button || GetFocus()==enabled_switch || GetFocus()==dblclick_switch || GetFocus()==startup_switch || GetFocus()==topmost_switch || GetFocus()==minimized_switch)
        SendMessageW(main_window,WM_COMMAND,(WPARAM)GetDlgCtrlID(GetFocus()),(LPARAM)(UINT_PTR)GetFocus());
      else SendMessageW(main_window,WM_COMMAND,ID_APPLY,0);
    }else if(!IsDialogMessageW(window,&m)){TranslateMessage(&m);DispatchMessageW(&m);}
  }
  if(mutex)CloseHandle(mutex);
  ExitProcess((UINT)m.wParam);
}
