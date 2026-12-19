#ifndef AUTOHIDECN_UI_PAINT_H
#define AUTOHIDECN_UI_PAINT_H

#include "../app.h"

APP_INTERNAL void paint_layout(HDC dc);
APP_INTERNAL void paint_switch(const DRAWITEMSTRUCT *di);
APP_INTERNAL void paint_github(const DRAWITEMSTRUCT *di);
APP_INTERNAL void paint_action_button(const DRAWITEMSTRUCT *di);
APP_INTERNAL BOOL is_switch_id(int id);

#endif
