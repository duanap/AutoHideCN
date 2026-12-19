/* Linux-only harness. Link only the production functions used below. */
#include <stdio.h>
#include <stdint.h>
#define __declspec(x)
#define memset test_memset
#ifdef TEST_SEPARATE
#include "../src/core/mouse.h"
#include "../src/core/validation.h"
#include "../src/core/timer.h"
#include "../src/core/text.h"
#include "../src/ui/settings.h"
#include "../src/ui/controls.h"
#else
#include "../src/AutoHideCN_native.c"
#endif
#undef memset

static int checks, failures;
static void expect(int ok, const char *name) {
  ++checks;
  if (!ok) { ++failures; fprintf(stderr,"FAIL %s\n",name); }
}
static void reset_clicks(void) { click_pending=click_released=click_burst=click_ready=0; }
int GetSystemMetrics(int id) { (void)id; return 4; }
UINT GetDoubleClickTime(void) { return 500; }
#include "logic_cases.h"
#include "timer_cases.h"

static RECT boxes[8];
int MulDiv(int a,int b,int c) { return (a*b+c/2)/c; }
BOOL InvalidateRect(HWND h,const RECT *r,BOOL erase) {
  (void)h; (void)r; (void)erase; return TRUE;
}
LRESULT SendMessageW(HWND h,UINT msg,WPARAM w,LPARAM l) {
  (void)h; (void)msg; (void)w; (void)l; return 0;
}
BOOL SetWindowPos(HWND h,HWND after,int x,int y,int w,int height,UINT flags) {
  (void)after; (void)flags;
  uintptr_t id=(uintptr_t)h;
  if (!id || id>COUNT(boxes)) return FALSE;
  boxes[id-1]=(RECT){x,y,x+w,y+height};
  return TRUE;
}
static void check_layout(void) {
  HWND *controls[]={&enabled_switch,&seconds_edit,&dblclick_switch,&startup_switch,
                    &minimized_switch,&topmost_switch,&github_button,&save_button};
  for (uintptr_t i=0;i<COUNT(controls);i++) *controls[i]=(HWND)(i+1);
  for (dpi=96;dpi<=192;dpi+=24) {
    for (UINT i=0;i<COUNT(boxes);i++) boxes[i]=(RECT){0};
    layout_ui();
    for (UINT i=0;i<COUNT(boxes);i++) {
      RECT a=boxes[i];
      expect(a.left>=0 && a.top>=0 && a.left<a.right && a.top<a.bottom &&
             a.right<=scale(420) && a.bottom<=scale(464),"control bounds");
      for (UINT j=0;j<i;j++) {
        RECT b=boxes[j];
        expect(a.right<=b.left || b.right<=a.left || a.bottom<=b.top || b.bottom<=a.top,
               "overlapping controls");
      }
    }
    expect(boxes[6].right<boxes[7].left,"GitHub before Save");
  }
}
int main(void) {
  check_logic();
  check_timer();
  check_layout();
  printf("%d checks, %d failures\n",checks,failures);
  return failures!=0;
}
