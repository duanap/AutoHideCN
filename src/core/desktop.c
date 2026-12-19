#include "desktop.h"
#include "explorer.h"
#include "text.h"
#include "timer.h"

APP_INTERNAL void refresh_desktop(void) {
  BOOL now;
  if(!locate_desktop()){KillTimer(main_window,TIMER_HIDE);return;}
  now=!IsWindowVisible(desktop_list);
  if(!known_desktop || now!=hidden){
    hidden=now;owned_hidden=0;known_desktop=1;
    if(!hidden)last_reveal=GetTickCount64();
    restart_countdown();
  }
}
APP_INTERNAL BOOL set_icons_visible(BOOL visible) {
  BOOL was_hidden;
  KillTimer(main_window,TIMER_TOGGLE);toggle_pending=0;
  refresh_desktop();if(!known_desktop)return 0;
  if(visible && system_icons_disabled())return 0;
  was_hidden=hidden;
  if(hidden==visible)ShowWindow(desktop_list,visible?SW_SHOWNA:SW_HIDE);
  hidden=!IsWindowVisible(desktop_list);
  if(!was_hidden && hidden)owned_hidden=1;
  if(!hidden)owned_hidden=0;
  if(!hidden)last_reveal=GetTickCount64();
  restart_countdown();
  return hidden==!visible;
}
APP_INTERNAL void restore_desktop(void) {
  if(owned_hidden && IsWindow(desktop_list) && !IsWindowVisible(desktop_list) && !system_icons_disabled())
    ShowWindow(desktop_list,SW_SHOWNA);
  owned_hidden=0;
}

/* Only data (LVHITTESTINFO), never code, is placed in Explorer. LVM_* messages
 * do not marshal pointers across processes. Fail closed on access/timeout errors. */
static BOOL list_blank_at(POINT point) {
  LVHITTESTINFO hit={0}; ULONG_PTR result=0; DWORD pid=0;RECT bounds;
  if(remote_timeout)return 0;
  if(!ScreenToClient(desktop_list,&point) || !GetClientRect(desktop_list,&bounds) ||
     point.x<0 || point.y<0 || point.x>=bounds.right || point.y>=bounds.bottom)return 0;
  if(!desktop_process){
    GetWindowThreadProcessId(desktop_list,&pid);
    desktop_process=OpenProcess(PROCESS_VM_OPERATION|PROCESS_VM_READ|PROCESS_VM_WRITE,FALSE,pid);
  }
  if(!desktop_process)return 0;
  if(!remote_hit)remote_hit=VirtualAllocEx(desktop_process,0,sizeof(hit),MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
  if(!remote_hit)return 0;
  hit.pt=point;hit.iItem=-1;
  if(!WriteProcessMemory(desktop_process,remote_hit,&hit,sizeof(hit),0))return 0;
  if(!SendMessageTimeoutW(desktop_list,LVM_HITTEST,0,(LPARAM)(UINT_PTR)remote_hit,
                          SMTO_BLOCK|SMTO_ABORTIFHUNG,100,&result)){
    remote_timeout=1;return 0;
  }
  if(!ReadProcessMemory(desktop_process,remote_hit,&hit,sizeof(hit),0))return 0;
  return (INT_PTR)result==-1 && hit.iItem==-1 && (hit.flags&1u)!=0; /* LVHT_NOWHERE */
}
APP_INTERNAL BOOL desktop_click_at(POINT pt) {
  HWND hit,root;WCHAR klass[48];DWORD a=0,b=0;
  refresh_desktop();if(!known_desktop)return 0;
  hit=WindowFromPoint(pt);if(!hit)return 0;
  root=GetAncestor(hit,GA_ROOT);if(!root)return 0;
  if(root!=desktop_root){
    if(!hidden)return 0;
    GetClassNameW(root,klass,COUNT(klass));
    if(!weq(klass,L"WorkerW") && !weq(klass,L"Progman"))return 0;
    GetWindowThreadProcessId(root,&a);GetWindowThreadProcessId(desktop_root,&b);
    if(!a || a!=b)return 0;
  }
  if(hit!=root && hit!=desktop_view && hit!=desktop_list)return 0;
  return hidden?1:list_blank_at(pt);
}
