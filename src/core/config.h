#ifndef AUTOHIDECN_CORE_CONFIG_H
#define AUTOHIDECN_CORE_CONFIG_H

#include "../app.h"

APP_INTERNAL void appdata_file(WCHAR*out,UINT cap,BOOL create);
APP_INTERNAL void load_settings(void);
APP_INTERNAL BOOL write_settings_from(LPCWSTR path,LPCWSTR source,int delay,BOOL auto_hide,BOOL toggle,BOOL minimized,BOOL topmost);
APP_INTERNAL BOOL write_settings_at(LPCWSTR path,int delay,BOOL auto_hide,BOOL toggle,BOOL minimized,BOOL topmost);
APP_INTERNAL BOOL startup_enabled(void);
APP_INTERNAL BOOL set_startup(BOOL wanted);

#endif
