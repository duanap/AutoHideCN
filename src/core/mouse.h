#ifndef AUTOHIDECN_CORE_MOUSE_H
#define AUTOHIDECN_CORE_MOUSE_H

#include "../app.h"

APP_INTERNAL BOOL register_click(UINT msg,POINT point,DWORD time,BOOL blank);
APP_INTERNAL void sync_mouse_hook(void);
APP_INTERNAL void finish_toggle(void);
APP_INTERNAL void on_mouse(WPARAM wp,LPARAM lp);

#endif
