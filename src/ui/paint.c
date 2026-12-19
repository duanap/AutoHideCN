#include "paint.h"
#include "controls.h"
#include "drawing.h"
#include "theme.h"

#define LABEL (DT_LEFT|DT_VCENTER|DT_SINGLELINE)
/* Small line icons use the same DIP grid as the controls. */
static void symbol(HDC dc,int id,int x,int y,COLORREF bg) {
  COLORREF c=colors.ink;
#define STROKE(a,b,d,e) line(dc,x+(a),y+(b),x+(d),y+(e),c,1)
  switch(id){
    case ID_ENABLED:
      STROKE(0,8,5,3);STROKE(5,3,11,3);STROKE(11,3,16,8);
      STROKE(16,8,11,13);STROKE(11,13,5,13);STROKE(5,13,0,8);
      rounded(dc,x+5,y+5,7,7,4,bg,c);break;
    case ID_SECONDS:
      rounded(dc,x,y,16,16,8,bg,c);STROKE(8,3,8,8);STROKE(8,8,12,8);break;
    case ID_DBLCLICK:
      rounded(dc,x+2,y,12,16,6,bg,c);STROKE(8,0,8,7);STROKE(8,7,13,7);break;
    case ID_STARTUP:
      rounded(dc,x+1,y+1,15,15,8,bg,c);fill_area(dc,x+5,y,7,4,bg);STROKE(8,0,8,8);break;
    case ID_MINIMIZED:
      STROKE(0,9,3,3);STROKE(3,3,13,3);STROKE(13,3,16,9);
      STROKE(16,9,16,14);STROKE(16,14,0,14);STROKE(0,14,0,9);
      STROKE(0,9,5,9);STROKE(5,9,7,11);STROKE(7,11,10,11);
      STROKE(10,11,12,9);STROKE(12,9,16,9);break;
    case ID_TOPMOST:
      STROKE(10,0,16,6);STROKE(16,6,11,9);STROKE(11,9,11,14);
      STROKE(11,14,2,5);STROKE(2,5,7,5);STROKE(7,5,10,0);STROKE(6,10,0,16);break;
  }
#undef STROKE
}
APP_INTERNAL void paint_layout(HDC dc) {
  fill_area(dc,0,0,420,464,colors.bg);
  for(int i=0;i<2;i++){
    int y=42+i*192;
    text_at(dc,i?L"启动与窗口":L"桌面图标",18,y-32,300,24,section_font,colors.ink,LABEL);
    rounded(dc,16,y,388,144,7,colors.panel,colors.hair);
    for(int j=1;j<3;j++)line(dc,17,y+48*j,403,y+48*j,colors.hair,1);
  }
  symbol(dc,ID_SECONDS,32,106,colors.panel);
  text_at(dc,L"隐藏延时",60,90,180,48,regular_font,colors.ink,LABEL);
  rounded(dc,278,98,84,32,4,colors.panel,GetFocus()==seconds_edit?colors.accent:colors.secondary);
  text_at(dc,L"秒",372,90,24,48,regular_font,colors.ink,LABEL);
  line(dc,16,396,404,396,colors.hair,1);
  if(ui_notice[0])text_at(dc,ui_notice,16,403,186,58,small_font,notice_error?colors.error:colors.ink,DT_LEFT|0x10u);
  else text_at(dc,L"关闭窗口后仍在托盘运行",16,396,186,68,small_font,colors.secondary,LABEL);
}
APP_INTERNAL void paint_switch(const DRAWITEMSTRUCT *di) {
  int id=(int)di->CtlID;
  HDC dc=di->hDC;WCHAR caption[80];
  BOOL on=ui_check_state[id];
  COLORREF bg=ui_hover[id]?colors.hover:colors.panel;
  COLORREF accent=(di->itemState&ODS_SELECTED)?colors.active:colors.accent;
  fill_area(dc,0,0,372,42,bg);
  symbol(dc,id,8,13,bg);
  GetWindowTextW(di->hwndItem,caption,COUNT(caption));
  text_at(dc,caption,36,0,276,42,regular_font,colors.ink,LABEL);
  rounded(dc,324,11,40,20,10,on?accent:bg,on?accent:colors.secondary);
  COLORREF knob=on?colors.contrast:colors.secondary;
  rounded(dc,on?348:328,15,12,12,6,knob,knob);
  if(di->itemState&ODS_FOCUS)DrawFocusRect(dc,&di->rcItem);
}
/* GitHub Octicons mark-github-16 at 2x. See licenses/Octicons-MIT.txt. */
APP_INTERNAL void paint_github(const DRAWITEMSTRUCT *di) {
  static const DWORD rows[32]={
    0x000ff000u,0x007ffe00u,0x01ffff80u,0x03ffffc0u,
    0x07ffffe0u,0x0ffffff0u,0x1ffffff8u,0x3f1ff8fcu,
    0x3f0000fcu,0x7f0000feu,0x7f0000feu,0x7f0000feu,
    0xfe00007fu,0xfe00007fu,0xfe00007fu,0xfe00007fu,
    0xfe00007fu,0xfe00007fu,0xfe00007fu,0xff0000ffu,
    0x7f8001feu,0x7fc003feu,0x79f81ffeu,0x3cf81ffcu,
    0x3c700ffcu,0x1e000ff8u,0x0f000ff0u,0x07d00fe0u,
    0x03f00fc0u,0x00f00f80u,0x00700e00u,0x00000000u
  };
  HDC dc=di->hDC;
  COLORREF ink=ui_hover[ID_GITHUB]?colors.accent:colors.ink;
  fill_area(dc,0,0,84,34,colors.bg);
  if(ui_hover[ID_GITHUB] || (di->itemState&ODS_SELECTED))
    rounded(dc,0,0,84,34,5,colors.hover,colors.hair);
  int size=scale(16);
  HBRUSH brush=CreateSolidBrush(ink);
  for(int y=0;y<size;y++){
    DWORD bits=rows[(y*32+15)/size];
    int start=-1;
    for(int x=0;x<=size;x++){
      BOOL set=x<size && (bits & (0x80000000u >> ((x*32+15)/size)));
      if(set && start<0)start=x;
      if(!set && start>=0){
        RECT r={scale(6)+start,scale(9)+y,scale(6)+x,scale(9)+y+1};
        FillRect(dc,&r,brush);start=-1;
      }
    }
  }
  DeleteObject(brush);
  text_at(dc,L"GitHub",27,0,57,34,regular_font,ink,LABEL);
  if(di->itemState&ODS_FOCUS)DrawFocusRect(dc,&di->rcItem);
}
APP_INTERNAL void paint_action_button(const DRAWITEMSTRUCT *di) {
  HDC dc=di->hDC;
  COLORREF fill=(ui_hover[ID_APPLY] || (di->itemState&ODS_SELECTED))?colors.active:colors.accent;
  fill_area(dc,0,0,104,34,colors.bg);
  rounded(dc,0,0,104,34,5,fill,fill);
  text_at(dc,L"保存设置",0,0,104,34,button_font,colors.contrast,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
  if(di->itemState&ODS_FOCUS){
    RECT f={scale(3),scale(3),scale(101),scale(31)};
    DrawFocusRect(dc,&f);
  }
}
APP_INTERNAL BOOL is_switch_id(int id) {
  return id==ID_ENABLED||id==ID_DBLCLICK||id==ID_STARTUP||id==ID_MINIMIZED||id==ID_TOPMOST;
}
