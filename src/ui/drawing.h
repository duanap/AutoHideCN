#ifndef AUTOHIDECN_UI_DRAWING_H
#define AUTOHIDECN_UI_DRAWING_H

#include "../app.h"

APP_INTERNAL void fill_area(HDC dc,int x,int y,int w,int h,COLORREF color);
APP_INTERNAL void rounded(HDC dc,int x,int y,int w,int h,int rad,COLORREF color,COLORREF border);
APP_INTERNAL void line(HDC dc,int x1,int y1,int x2,int y2,COLORREF color,int thick);
APP_INTERNAL void text_at(HDC dc,LPCWSTR txt,int x,int y,int w,int h,HFONT font,COLORREF color,UINT flags);

#endif
