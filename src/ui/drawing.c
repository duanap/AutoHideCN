#include "drawing.h"
#include "controls.h"

APP_INTERNAL void fill_area(HDC dc,int x,int y,int w,int h,COLORREF color) {
  RECT r;HBRUSH brush;
  r.left=scale(x);r.top=scale(y);r.right=scale(x+w);r.bottom=scale(y+h);
  brush=CreateSolidBrush(color);FillRect(dc,&r,brush);DeleteObject((HGDIOBJ)brush);
}
APP_INTERNAL void rounded(HDC dc,int x,int y,int w,int h,int rad,COLORREF color,COLORREF border) {
  HBRUSH brush=CreateSolidBrush(color);HGDIOBJ old_brush;
  HGDIOBJ pen=CreatePen(PS_SOLID,scale(1),border),old_pen;
  old_brush=SelectObject(dc,(HGDIOBJ)brush);old_pen=SelectObject(dc,pen);
  RoundRect(dc,scale(x),scale(y),scale(x+w),scale(y+h),scale(rad*2),scale(rad*2));
  SelectObject(dc,old_brush);SelectObject(dc,old_pen);
  DeleteObject((HGDIOBJ)brush);DeleteObject(pen);
}
APP_INTERNAL void line(HDC dc,int x1,int y1,int x2,int y2,COLORREF color,int thick) {
  HGDIOBJ pen=CreatePen(PS_SOLID,scale(thick),color),prev=SelectObject(dc,pen);
  MoveToEx(dc,scale(x1),scale(y1),0);LineTo(dc,scale(x2),scale(y2));
  SelectObject(dc,prev);DeleteObject(pen);
}
APP_INTERNAL void text_at(HDC dc,LPCWSTR txt,int x,int y,int w,int h,HFONT font,COLORREF color,UINT flags) {
  RECT r={scale(x),scale(y),scale(x+w),scale(y+h)};
  HGDIOBJ old=SelectObject(dc,(HGDIOBJ)font);
  SetBkMode(dc,TRANSPARENT);SetTextColor(dc,color);
  DrawTextW(dc,txt,-1,&r,flags|DT_NOPREFIX);
  SelectObject(dc,old);
}
