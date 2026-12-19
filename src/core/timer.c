#include "timer.h"
#include "explorer.h"

APP_INTERNAL void restart_countdown(void) {
  ULONGLONG elapsed,delay;
  KillTimer(main_window,TIMER_HIDE);
  if(!enabled || paused || toggle_pending || !known_desktop || hidden || shutting_down || system_icons_disabled())return;
  elapsed=GetTickCount64()-last_reveal;delay=(ULONGLONG)(UINT)seconds*1000u;
  SetTimer(main_window,TIMER_HIDE,(UINT)(elapsed>=delay?1:delay-elapsed),0);
}
