#ifndef AUTOHIDECN_CORE_DESKTOP_H
#define AUTOHIDECN_CORE_DESKTOP_H

#include "../app.h"

APP_INTERNAL void refresh_desktop(void);
APP_INTERNAL BOOL set_icons_visible(BOOL visible);
APP_INTERNAL void restore_desktop(void);
APP_INTERNAL BOOL desktop_click_at(POINT pt);

#endif
