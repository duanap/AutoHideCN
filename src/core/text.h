#ifndef AUTOHIDECN_CORE_TEXT_H
#define AUTOHIDECN_CORE_TEXT_H

#include "../app.h"

APP_INTERNAL UINT wlen(const WCHAR *s);
APP_INTERNAL BOOL weq(const WCHAR*a,const WCHAR*b);
APP_INTERNAL void wcopy(WCHAR *d,UINT cap,const WCHAR*s);
APP_INTERNAL void wappend(WCHAR*d,UINT cap,const WCHAR*s);
APP_INTERNAL void wnum(WCHAR*d,UINT cap,unsigned value);

#endif
