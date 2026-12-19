#ifndef AUTOHIDECN_UI_THEME_H
#define AUTOHIDECN_UI_THEME_H

#include "../app.h"

typedef struct {
  COLORREF bg,panel,hair,ink,secondary,accent,contrast,hover,active,error;
} Palette;
#ifndef AUTOHIDE_UNITY
extern Palette colors;
#endif
APP_INTERNAL void apply_theme(HWND window);

#endif
