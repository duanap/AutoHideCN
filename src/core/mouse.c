#include "mouse.h"
#include "desktop.h"
#include "timer.h"
#include "../ui/settings.h"

static LRESULT mouse_proc(int code,WPARAM msg,LPARAM data) {
  if(code==HC_ACTION && main_window && !shutting_down &&
     (msg==WM_LBUTTONDOWN || msg==WM_LBUTTONUP || msg==WM_RBUTTONDOWN || msg==WM_MBUTTONDOWN)){
    MSLLHOOKSTRUCT*mouse=(MSLLHOOKSTRUCT*)(UINT_PTR)data;
    /* Queue coordinates/time only: no cross-process calls inside the LL hook. */
    PostMessageW(main_window,MSG_MOUSE,((WPARAM)mouse->time<<32)|msg,
       (LPARAM)(((ULONGLONG)(DWORD)mouse->pt.y<<32)|(DWORD)mouse->pt.x));
  }
  return CallNextHookEx(mouse_hook,code,msg,data);
}
APP_INTERNAL void sync_mouse_hook(void) {
  click_pending=0;click_released=0;click_burst=0;click_ready=0;left_down=0;
  KillTimer(main_window,TIMER_TOGGLE);toggle_pending=0;
  restart_countdown();
  if(!double_click_toggle){if(mouse_hook)UnhookWindowsHookEx(mouse_hook);mouse_hook=0;return;}
  if(mouse_hook)return;
  mouse_hook=SetWindowsHookExW(WH_MOUSE_LL,mouse_proc,instance,0);
  if(!mouse_hook)notice(L"无法监听双击，请通过托盘操作",1);
}
static BOOL near_point(POINT a,POINT b,int width,int height) {
  LONGLONG dx=(LONGLONG)a.x-b.x,dy=(LONGLONG)a.y-b.y;
  return dx>=-width/2 && dx<=width/2 && dy>=-height/2 && dy<=height/2;
}
APP_INTERNAL BOOL register_click(UINT msg,POINT point,DWORD time,BOOL blank) {
  BOOL same;
  if(msg==WM_LBUTTONUP){
    click_released=click_pending && near_point(point,click_point,GetSystemMetrics(SM_CXDRAG),GetSystemMetrics(SM_CYDRAG));
    BOOL fire=click_ready && click_released && blank && (DWORD)(time-click_time)<=GetDoubleClickTime();
    click_ready=0;
    if(!click_released)click_pending=0;
    return fire;
  }
  if(msg!=WM_LBUTTONDOWN || !blank){
    click_pending=0;click_burst=0;click_released=0;click_ready=0;return 0;
  }
  same=click_pending && (DWORD)(time-click_time)<=GetDoubleClickTime() &&
       near_point(point,click_point,GetSystemMetrics(SM_CXDOUBLECLK),GetSystemMetrics(SM_CYDOUBLECLK));
  BOOL fire=same && click_released && !click_burst;
  click_ready=fire;
  if(fire)click_burst=1;
  else if(!same)click_burst=0;
  /* Keep a consumed burst until a time/distance break, so a triple/quadruple
   * click never toggles twice. Each pair requires a released first click. */
  click_pending=1;click_released=0;click_time=time;click_point=point;
  return 0; /* The second down only arms the pair. Never change its target yet. */
}
static void defer_toggle(POINT point) {
  toggle_pending=1;toggle_show=hidden;toggle_list=desktop_list;toggle_point=point;
  KillTimer(main_window,TIMER_HIDE);
  /* LL notifications precede Explorer's input handling. Let both releases and
   * native double-click/focus processing finish before hiding the list view. */
  if(!SetTimer(main_window,TIMER_TOGGLE,75,0)){
    toggle_pending=0;restart_countdown();notice(L"无法切换桌面图标，请稍后重试",1);
  }
}
APP_INTERNAL void finish_toggle(void) {
  BOOL show=toggle_show;HWND list=toggle_list;
  KillTimer(main_window,TIMER_TOGGLE);
  if(!toggle_pending)return;
  if(left_down){SetTimer(main_window,TIMER_TOGGLE,75,0);return;}
  toggle_pending=0;
  if(double_click_toggle && !shutting_down && desktop_click_at(toggle_point) && desktop_list==list)
    set_icons_visible(show);
  else restart_countdown();
}
APP_INTERNAL void on_mouse(WPARAM wp,LPARAM lp) {
  DWORD time=(DWORD)(wp>>32);UINT msg=(UINT)wp;
  POINT point={(LONG)(DWORD)lp,(LONG)(DWORD)((ULONGLONG)lp>>32)};
  if(!double_click_toggle)return;
  if(msg==WM_LBUTTONDOWN)left_down=1;
  if(msg==WM_LBUTTONUP){
    left_down=0;
    if(toggle_pending)SetTimer(main_window,TIMER_TOGGLE,75,0);
  }
  BOOL blank=(msg==WM_LBUTTONDOWN || (msg==WM_LBUTTONUP && click_ready))?desktop_click_at(point):0;
  if(register_click(msg,point,time,blank))defer_toggle(point);
}
