#include "explorer.h"
#include "text.h"

static void visibility_event(HANDLE,DWORD,HWND,LONG,LONG,DWORD,DWORD);
static BOOL find_defview_cb(HWND window, LPARAM param) {
  HWND*items=(HWND*)(UINT_PTR)param;HWND view=FindWindowExW(window,0,L"SHELLDLL_DefView",0);
  if(view){items[0]=view;items[1]=GetAncestor(view,GA_ROOT);return 0;}return 1;
}
static BOOL find_list_cb(HWND child,LPARAM param) {
  WCHAR klass[64];GetClassNameW(child,klass,COUNT(klass));
  if(weq(klass,L"SysListView32")){*(HWND*)(UINT_PTR)param=child;return 0;}return 1;
}
APP_INTERNAL BOOL locate_desktop(void) {
  HWND view,root,list,windows[2]={0,0};
  if(desktop_list && IsWindow(desktop_list) && desktop_root && IsWindow(desktop_root))return 1;
  if(visibility_hook){UnhookWinEvent(visibility_hook);visibility_hook=0;}
  if(remote_hit && !remote_timeout)VirtualFreeEx(desktop_process,remote_hit,0,MEM_RELEASE);
  /* A timed-out receiver might still access the remote page. In that exceptional
   * case Explorer reclaims the page on exit; never reuse or free it prematurely. */
  remote_hit=0;remote_timeout=0;
  if(desktop_process){CloseHandle(desktop_process);desktop_process=0;}
  desktop_list=0;desktop_root=0;desktop_view=0;
  known_desktop=0;owned_hidden=0;
  view=FindWindowW(L"Progman",0);
  if(view)view=FindWindowExW(view,0,L"SHELLDLL_DefView",0);
  if(view){windows[0]=view;windows[1]=GetAncestor(view,GA_ROOT);}
  else EnumWindows(find_defview_cb,(LPARAM)(UINT_PTR)windows);
  view=windows[0];root=windows[1];
  if(!view){desktop_list=0;desktop_root=0;return 0;}
  list=FindWindowExW(view,0,L"SysListView32",0);
  if(!list)EnumChildWindows(view,find_list_cb,(LPARAM)(UINT_PTR)&list);
  if(!list){desktop_list=0;desktop_root=0;return 0;}
  desktop_list=list;desktop_root=root;desktop_view=view;
  {DWORD pid=0;GetWindowThreadProcessId(list,&pid);
    if(pid)visibility_hook=SetWinEventHook(EVENT_OBJECT_CREATE,EVENT_OBJECT_HIDE,0,visibility_event,pid,0,WINEVENT_SKIPOWNPROCESS);}
  return 1;
}

APP_INTERNAL BOOL system_icons_disabled(void) {
  HKEY key=0;DWORD value=0,size=sizeof(value),type=0;
  if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",0,KEY_QUERY_VALUE,&key)!=0)return 0;
  if(RegQueryValueExW(key,L"HideIcons",0,&type,(BYTE*)&value,&size)!=0 || type!=4 || size!=4)value=0;
  RegCloseKey(key);return value!=0;
}
static void visibility_event(HANDLE hook,DWORD event,HWND window,LONG object,LONG child,DWORD thread,DWORD time) {
  (void)hook;(void)child;(void)thread;(void)time;
  if(shutting_down || object!=OBJID_WINDOW)return;
  if(window==desktop_list || window==desktop_view || window==desktop_root ||
     (event==EVENT_OBJECT_CREATE && !IsWindow(desktop_list)))PostMessageW(main_window,MSG_DESKTOP,0,0);
}
