#ifndef AUTOHIDECN_UI_SETTINGS_H
#define AUTOHIDECN_UI_SETTINGS_H

#include "../app.h"

APP_INTERNAL void create_fonts(void);
APP_INTERNAL void layout_ui(void);
APP_INTERNAL void create_ui(void);
APP_INTERNAL void notice(LPCWSTR text,BOOL error);
APP_INTERNAL BOOL apply_settings(void);

#endif
