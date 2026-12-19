#include "theme.h"

APP_INTERNAL Palette colors;
static const Palette light_colors={
  0xfaf6f3,0xffffff,0xebe7e4,0x201f1e,0x625d58,0xc76600,0xffffff,0xfaf6f1,0xaf5900,0x1724b4
};
static const Palette dark_colors={
  0x2a2624,0x363230,0x45403e,0xfafafa,0xc9c4c1,0xf2c660,0x201b16,0x413c39,0xe5b951,0x9999ff
};
static BOOL system_dark(void) {
  HKEY key=0;DWORD light=1,size=sizeof(light),type=0;
  if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",0,KEY_QUERY_VALUE,&key))return FALSE;
  LONG result=RegQueryValueExW(key,L"AppsUseLightTheme",0,&type,(BYTE*)&light,&size);
  RegCloseKey(key);
  return !result && type==4 && size==sizeof(light) && light==0;
}
APP_INTERNAL void apply_theme(HWND window) {
  BOOL dark=system_dark();
  Palette next=dark?dark_colors:light_colors;
  if(edit_brush && colors.bg==next.bg)return;
  HBRUSH brush=CreateSolidBrush(next.panel);
  if(!brush)return;
  if(edit_brush)DeleteObject(edit_brush);
  edit_brush=brush;colors=next;
  DWORD corner=2,backdrop=2;
  if(DwmSetWindowAttribute(window,20,&dark,sizeof(dark))<0)
    DwmSetWindowAttribute(window,19,&dark,sizeof(dark));
  DwmSetWindowAttribute(window,33,&corner,sizeof(corner));
  DwmSetWindowAttribute(window,38,&backdrop,sizeof(backdrop));
  InvalidateRect(window,0,FALSE);
  HWND children[]={enabled_switch,seconds_edit,dblclick_switch,startup_switch,minimized_switch,topmost_switch,github_button,save_button};
  for(UINT i=0;i<COUNT(children);i++)if(children[i])InvalidateRect(children[i],0,TRUE);
}
