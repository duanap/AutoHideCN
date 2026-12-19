#ifndef AUTOHIDECN_UI_CONTROLS_H
#define AUTOHIDECN_UI_CONTROLS_H

#include "../app.h"

APP_INTERNAL int scale(int x);
APP_INTERNAL LRESULT number_proc(HWND window,UINT msg,WPARAM wp,LPARAM lp);
APP_INTERNAL HWND control(LPCWSTR cls,LPCWSTR txt,DWORD style,int x,int y,int w,int h,int id,DWORD ex);
APP_INTERNAL void checked(HWND h,BOOL v);
APP_INTERNAL BOOL ischecked(HWND h);

#endif
