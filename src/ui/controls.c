#include "controls.h"
#include "../core/text.h"
#include "../core/validation.h"
#include "settings.h"

APP_INTERNAL int scale(int x) {return MulDiv(x,(int)dpi,96);}
static LRESULT hover_proc(HWND window,UINT msg,WPARAM wp,LPARAM lp) {
  int id=GetDlgCtrlID(window);
  if(id>=0 && id<(int)COUNT(ui_hover)){
    if(msg==WM_MOUSEMOVE && !ui_hover[id]){
      TRACKMOUSEEVENT track={sizeof(track),TME_LEAVE,window,0};
      ui_hover[id]=1;TrackMouseEvent(&track);InvalidateRect(window,0,FALSE);
    }else if(msg==WM_MOUSELEAVE){ui_hover[id]=0;InvalidateRect(window,0,FALSE);}
  }
  return CallWindowProcW(button_proc,window,msg,wp,lp);
}
APP_INTERNAL LRESULT number_proc(HWND window,UINT msg,WPARAM wp,LPARAM lp) {
  if(msg==WM_CHAR && wp>=32 && (wp<L'0' || wp>L'9'))return 0;
  if(msg==WM_SETTEXT && !digits_only((LPCWSTR)(UINT_PTR)lp))return 0;
  if(msg==WM_PASTE){
    BOOL valid=0;
    if(OpenClipboard(window)){
      HANDLE data=GetClipboardData(CF_UNICODETEXT);
      if(data){LPCWSTR text=(LPCWSTR)GlobalLock(data);valid=digits_only(text);if(text)GlobalUnlock(data);}
      CloseClipboard();
    }
    if(!valid){notice(L"隐藏时间只能输入整数",1);return 0;}
  }
  return CallWindowProcW(edit_proc,window,msg,wp,lp);
}
APP_INTERNAL HWND control(LPCWSTR cls,LPCWSTR txt,DWORD style,int x,int y,int w,int h,int id,DWORD ex) {
  HWND c=CreateWindowExW(ex,cls,txt,WS_CHILD|WS_VISIBLE|style,scale(x),scale(y),scale(w),scale(h),main_window,(HMENU)(INT_PTR)id,instance,0);
  if(c && regular_font)SendMessageW(c,WM_SETFONT,(WPARAM)(UINT_PTR)regular_font,TRUE);
  if(c && weq(cls,L"BUTTON")){
    WNDPROC prev=(WNDPROC)(UINT_PTR)SetWindowLongPtrW(c,GWLP_WNDPROC,(LONGLONG)(UINT_PTR)hover_proc);
    if(!button_proc)button_proc=prev;
  }
  return c;
}

APP_INTERNAL void checked(HWND h,BOOL v) {
  int id;if(!h)return;id=GetDlgCtrlID(h);
  if(id>=0 && id<(int)COUNT(ui_check_state)){ui_check_state[id]=v!=0;InvalidateRect(h,0,1);}
}
APP_INTERNAL BOOL ischecked(HWND h) {
  int id;if(!h)return 0;id=GetDlgCtrlID(h);
  return id>=0 && id<(int)COUNT(ui_check_state)?ui_check_state[id]:0;
}
