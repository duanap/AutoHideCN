/* Deterministic clock and Explorer preference for both Linux test builds. */
static ULONGLONG now_ms;
static UINT remaining;
static DWORD hide_icons;
ULONGLONG GetTickCount64(void) { return now_ms; }
BOOL KillTimer(HWND w,UINT_PTR id) {
  (void)w;
  if (id==TIMER_HIDE) remaining=0;
  return TRUE;
}
LRESULT SetTimer(HWND w,UINT_PTR id,UINT ms,void *proc) {
  (void)w; (void)proc;
  if (id==TIMER_HIDE) remaining=ms;
  return id;
}
LONG RegOpenKeyExW(HKEY root,LPCWSTR path,DWORD options,DWORD access,HKEY *key) {
  (void)path; (void)options; (void)access;
  *key=root;
  return 0;
}
LONG RegQueryValueExW(HKEY key,LPCWSTR name,DWORD *reserved,DWORD *type,BYTE *data,DWORD *size) {
  (void)key; (void)reserved;
  if (!weq(name,L"HideIcons") || *size<sizeof(DWORD)) return 2;
  *type=4; *size=sizeof(DWORD); *(DWORD *)data=hide_icons;
  return 0;
}
LONG RegCloseKey(HKEY key) { (void)key; return 0; }

static void check_timer(void) {
  enabled=known_desktop=TRUE;
  seconds=5;
  now_ms=last_reveal=10000;
  restart_countdown();
  expect(remaining==5000,"initial delay");
  now_ms+=1250;
  restart_countdown();
  expect(remaining==3750,"use remaining delay");
  BOOL *stop[]={&paused,&toggle_pending,&hidden,&shutting_down};
  for (UINT i=0;i<COUNT(stop);i++) {
    *stop[i]=TRUE;
    restart_countdown();
    expect(!remaining,"cancel stale countdown");
    *stop[i]=FALSE;
    restart_countdown();
    expect(remaining==3750,"resume without extending");
  }
  hide_icons=1;
  restart_countdown();
  expect(!remaining,"respect system preference");
  hide_icons=0; known_desktop=FALSE;
  restart_countdown();
  expect(!remaining,"wait for Explorer");
  known_desktop=TRUE; now_ms+=5000;
  restart_countdown();
  expect(remaining==1,"overdue timer");
  enabled=FALSE;
  restart_countdown();
  expect(!remaining,"disabled");
}
