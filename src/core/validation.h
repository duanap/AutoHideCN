#ifndef AUTOHIDECN_CORE_VALIDATION_H
#define AUTOHIDECN_CORE_VALIDATION_H

#include "../app.h"

APP_INTERNAL BOOL digits_only(LPCWSTR text);
APP_INTERNAL int parse_seconds(const WCHAR*text);

#endif
