#ifndef AUTOHIDECN_PLATFORM_WIN32_H
#define AUTOHIDECN_PLATFORM_WIN32_H

typedef unsigned char BYTE;
typedef unsigned short WORD, WCHAR, ATOM;
typedef unsigned int UINT, DWORD, COLORREF;
typedef int BOOL, INT, LONG;
typedef long long LONGLONG, INT_PTR, LPARAM, LRESULT;
typedef unsigned long long ULONGLONG, UINT_PTR, ULONG_PTR, WPARAM;
typedef void *PVOID, *HANDLE, *HINSTANCE, *HMODULE, *HWND, *HICON, *HCURSOR,
             *HBRUSH, *HDC, *HFONT, *HMENU, *HHOOK, *HKEY, *HGDIOBJ;
typedef const WCHAR *LPCWSTR;
typedef WCHAR *LPWSTR;
#define API __declspec(dllimport)
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))
#define LOWORD(x) ((WORD)((UINT_PTR)(x) & 65535u))
#define RGBW(r,g,b) ((COLORREF)((r)|((g)<<8)|((b)<<16)))
#define FALSE 0
#define TRUE 1
#define WM_NULL 0x0000u
#define WM_CREATE 0x0001u
#define WM_DESTROY 0x0002u
#define WM_CLOSE 0x0010u
#define WM_ENDSESSION 0x0016u
#define WM_QUERYENDSESSION 0x0011u
#define WM_DPICHANGED 0x02e0u
#define WM_MOUSEMOVE 0x0200u
#define WM_MOUSELEAVE 0x02a3u
#define WM_LBUTTONUP 0x0202u
#define WM_SETFOCUS 0x0007u
#define WM_KILLFOCUS 0x0008u
#define WM_CHAR 0x0102u
#define WM_KEYDOWN 0x0100u
#define WM_PASTE 0x0302u
#define WM_SETTEXT 0x000cu
#define WM_GETDLGCODE 0x0087u
#define WM_CTLCOLOREDIT 0x0133u
#define WM_ERASEBKGND 0x0014u
#define WM_PAINT 0x000fu
#define WM_DRAWITEM 0x002bu
#define WM_COMMAND 0x0111u
#define WM_TIMER 0x0113u
#define WM_SETFONT 0x0030u
#define WM_LBUTTONDOWN 0x0201u
#define WM_LBUTTONDBLCLK 0x0203u
#define WM_RBUTTONDOWN 0x0204u
#define WM_RBUTTONUP 0x0205u
#define WM_MBUTTONDOWN 0x0207u
#define WM_CONTEXTMENU 0x007bu
#define WM_USER 0x0400u
#define WM_APP 0x8000u
#define ES_CENTER 0x0001u
#define WS_CLIPCHILDREN 0x02000000u
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_CAPTION 0x00c00000u
#define WS_SYSMENU 0x00080000u
#define WS_MINIMIZEBOX 0x00020000u
#define WS_TABSTOP 0x00010000u
#define WS_VSCROLL 0x00200000u
#define WS_EX_CLIENTEDGE 0x00000200u
#define SS_LEFT 0
#define BS_PUSHBUTTON 0
#define BS_DEFPUSHBUTTON 1
#define ES_NUMBER 0x2000u
#define ES_AUTOHSCROLL 0x0080u
#define EM_SETLIMITTEXT 0x00c5u
#define EM_SETSEL 0x00b1u
#define EN_SETFOCUS 0x0100u
#define EN_KILLFOCUS 0x0200u
#define BS_OWNERDRAW 0x0000000bu
#define BN_CLICKED 0u
#define ODS_SELECTED 0x0001u
#define ODS_FOCUS 0x0010u
#define DT_LEFT 0x0000u
#define DT_CENTER 0x0001u
#define DT_VCENTER 0x0004u
#define DT_SINGLELINE 0x0020u
#define DT_NOPREFIX 0x0800u
#define TRANSPARENT 1
#define PS_SOLID 0
#define SW_HIDE 0
#define SW_SHOWNORMAL 1
#define SW_SHOWNA 8
#define SWP_NOSIZE 0x0001u
#define SWP_NOMOVE 0x0002u
#define SWP_NOACTIVATE 0x0010u
#define MB_OK 0
#define MB_ICONWARNING 0x30u
#define MB_ICONINFORMATION 0x40u
#define MF_STRING 0u
#define MF_SEPARATOR 0x0800u
#define MF_CHECKED 0x0008u
#define TPM_RIGHTBUTTON 0x0002u
#define TPM_NONOTIFY 0x0080u
#define TPM_RETURNCMD 0x0100u
#define NIF_MESSAGE 1u
#define NIF_ICON 2u
#define NIF_TIP 4u
#define NIM_ADD 0u
#define NIM_MODIFY 1u
#define NIM_DELETE 2u
#define NIM_SETVERSION 4u
#define NOTIFYICON_VERSION_4 4u
#define NIN_SELECT WM_USER
#define ERROR_SUCCESS 0u
#define ERROR_FILE_NOT_FOUND 2u
#define ERROR_ALREADY_EXISTS 183u
#define INVALID_FILE_ATTRIBUTES 0xffffffffu
#define REG_SZ 1u
#define KEY_QUERY_VALUE 0x0001u
#define KEY_SET_VALUE 0x0002u
#define GA_ROOT 2u
#define HC_ACTION 0
#define WH_MOUSE_LL 14
#define LOGPIXELSX 88
#define FW_NORMAL 400
#define FW_SEMIBOLD 600
#define DEFAULT_CHARSET 1
#define CLEARTYPE_QUALITY 5
#define FF_SWISS 32
#define COLOR_WINDOW 5
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define SM_CXDOUBLECLK 36
#define SM_CYDOUBLECLK 37
#define SM_CXDRAG 68
#define SM_CYDRAG 69
#define GWLP_WNDPROC (-4)
#define TME_LEAVE 0x00000002u
#define EVENT_OBJECT_CREATE 0x8000u
#define EVENT_OBJECT_DESTROY 0x8001u
#define EVENT_OBJECT_SHOW 0x8002u
#define EVENT_OBJECT_HIDE 0x8003u
#define OBJID_WINDOW 0
#define WINEVENT_SKIPOWNPROCESS 2u
#define LVM_HITTEST 0x1012u
#define SMTO_BLOCK 1u
#define SMTO_ABORTIFHUNG 2u
#define PROCESS_VM_OPERATION 8u
#define PROCESS_VM_READ 16u
#define PROCESS_VM_WRITE 32u
#define MEM_COMMIT 0x1000u
#define MEM_RESERVE 0x2000u
#define MEM_RELEASE 0x8000u
#define PAGE_READWRITE 4u
#define CF_UNICODETEXT 13u
#define HKEY_CURRENT_USER ((HKEY)(INT_PTR)(LONG)0x80000001u)
#define HWND_TOPMOST ((HWND)(INT_PTR)-1)
#define HWND_NOTOPMOST ((HWND)(INT_PTR)-2)
#define IDC_ARROW ((LPCWSTR)(UINT_PTR)32512)
#define IDI_APPLICATION ((LPCWSTR)(UINT_PTR)32512)

typedef struct { LONG x, y; } POINT;
typedef struct { LONG left, top, right, bottom; } RECT;
typedef struct {
    HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam;
    DWORD time; POINT pt; DWORD lPrivate;
} MSG;
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef struct {
    UINT cbSize, style; WNDPROC lpfnWndProc;
    INT cbClsExtra, cbWndExtra; HINSTANCE hInstance;
    HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground;
    LPCWSTR lpszMenuName, lpszClassName; HICON hIconSm;
} WNDCLASSEXW;
typedef struct {
    DWORD cbSize; HWND hWnd; UINT uID, uFlags, uCallbackMessage; HICON hIcon;
    WCHAR szTip[128]; DWORD dwState, dwStateMask; WCHAR szInfo[256];
    UINT uVersion; WCHAR szInfoTitle[64]; DWORD dwInfoFlags;
    BYTE guidItem[16]; HICON hBalloonIcon;
} NOTIFYICONDATAW;
typedef struct { POINT pt; DWORD mouseData, flags, time; ULONG_PTR dwExtraInfo; } MSLLHOOKSTRUCT;
typedef struct {
    HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32];
} PAINTSTRUCT;
typedef struct {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem; HDC hDC; RECT rcItem; ULONG_PTR itemData;
} DRAWITEMSTRUCT;
typedef struct { DWORD cbSize, dwFlags; HWND hwndTrack; DWORD dwHoverTime; } TRACKMOUSEEVENT;
typedef struct { POINT pt; UINT flags; int iItem, iSubItem, iGroup; } LVHITTESTINFO;
typedef struct { DWORD attributes; DWORD creation[2],access[2],write[2],size_high,size_low; } FILE_ATTRIBUTES;

_Static_assert(sizeof(WCHAR)==2, "Windows requires 16-bit WCHAR");
_Static_assert(sizeof(MSG)==48, "MSG layout mismatch");
_Static_assert(sizeof(WNDCLASSEXW)==80, "WNDCLASSEXW layout mismatch");
_Static_assert(sizeof(NOTIFYICONDATAW)==976, "NOTIFYICONDATAW layout mismatch");
_Static_assert(sizeof(MSLLHOOKSTRUCT)==32, "MSLLHOOKSTRUCT layout mismatch");
_Static_assert(sizeof(PAINTSTRUCT)==72, "PAINTSTRUCT layout mismatch");
_Static_assert(sizeof(DRAWITEMSTRUCT)==64, "DRAWITEMSTRUCT layout mismatch");

/* Imports are supplied by the Windows OS; no C/C++ runtime required. */
API HMODULE GetModuleHandleW(LPCWSTR);
API DWORD GetModuleFileNameW(HMODULE, LPWSTR, DWORD);
API DWORD GetEnvironmentVariableW(LPCWSTR, LPWSTR, DWORD);
API DWORD GetFileAttributesW(LPCWSTR);
API BOOL GetFileAttributesExW(LPCWSTR,int,FILE_ATTRIBUTES*);
API BOOL CreateDirectoryW(LPCWSTR, void*);
API BOOL CopyFileW(LPCWSTR, LPCWSTR, BOOL);
API BOOL MoveFileExW(LPCWSTR,LPCWSTR,DWORD);
API BOOL DeleteFileW(LPCWSTR);
API BOOL SetFileAttributesW(LPCWSTR,DWORD);
API UINT GetPrivateProfileStringW(LPCWSTR,LPCWSTR,LPCWSTR,LPWSTR,DWORD,LPCWSTR);
API HANDLE OpenProcess(DWORD,BOOL,DWORD);
API PVOID VirtualAllocEx(HANDLE,PVOID,ULONGLONG,DWORD,DWORD);
API BOOL VirtualFreeEx(HANDLE,PVOID,ULONGLONG,DWORD);
API BOOL WriteProcessMemory(HANDLE,PVOID,const void*,ULONGLONG,ULONGLONG*);
API BOOL ReadProcessMemory(HANDLE,const void*,PVOID,ULONGLONG,ULONGLONG*);
API PVOID GlobalLock(HANDLE);
API BOOL GlobalUnlock(HANDLE);
API UINT GetPrivateProfileIntW(LPCWSTR, LPCWSTR, INT, LPCWSTR);
API BOOL WritePrivateProfileStringW(LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR);
API HANDLE CreateMutexW(void*, BOOL, LPCWSTR);
API DWORD GetLastError(void);
API BOOL CloseHandle(HANDLE);
API ULONGLONG GetTickCount64(void);
API HINSTANCE ShellExecuteW(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int);
API void *GetProcAddress(HMODULE, const char*);
API void ExitProcess(UINT);
API BOOL SetProcessDPIAware(void);
API UINT GetDoubleClickTime(void);
API BOOL ScreenToClient(HWND,POINT*);
API LRESULT SendMessageTimeoutW(HWND,UINT,WPARAM,LPARAM,UINT,UINT,ULONG_PTR*);
API HANDLE SetWinEventHook(DWORD,DWORD,HMODULE,void (*)(HANDLE,DWORD,HWND,LONG,LONG,DWORD,DWORD),DWORD,DWORD,DWORD);
API BOOL UnhookWinEvent(HANDLE);
API LONGLONG SetWindowLongPtrW(HWND,int,LONGLONG);
API LRESULT CallWindowProcW(WNDPROC,HWND,UINT,WPARAM,LPARAM);
API BOOL TrackMouseEvent(TRACKMOUSEEVENT*);
API HWND GetFocus(void);
API BOOL IsDialogMessageW(HWND,MSG*);
API BOOL OpenClipboard(HWND);
API HANDLE GetClipboardData(UINT);
API BOOL CloseClipboard(void);
API int GetSystemMetrics(int);
API HCURSOR LoadCursorW(HINSTANCE,LPCWSTR);
API HICON LoadIconW(HINSTANCE,LPCWSTR);
API ATOM RegisterClassExW(const WNDCLASSEXW*);
API HWND CreateWindowExW(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*);
API BOOL AdjustWindowRectEx(RECT*,DWORD,BOOL,DWORD);
API BOOL ShowWindow(HWND,int);
API BOOL UpdateWindow(HWND);
API BOOL SetForegroundWindow(HWND);
API BOOL SetWindowPos(HWND,HWND,int,int,int,int,UINT);
API BOOL IsWindow(HWND);
API BOOL IsWindowVisible(HWND);
API HWND FindWindowW(LPCWSTR,LPCWSTR);
API HWND FindWindowExW(HWND,HWND,LPCWSTR,LPCWSTR);
API BOOL EnumWindows(BOOL (*)(HWND,LPARAM),LPARAM);
API BOOL EnumChildWindows(HWND,BOOL (*)(HWND,LPARAM),LPARAM);
API HWND GetAncestor(HWND,UINT);
API int GetClassNameW(HWND,LPWSTR,int);
API HWND WindowFromPoint(POINT);
API DWORD GetWindowThreadProcessId(HWND,DWORD*);
API LRESULT DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
API BOOL DestroyWindow(HWND);
API int GetMessageW(MSG*,HWND,UINT,UINT);
API BOOL TranslateMessage(const MSG*);
API LRESULT DispatchMessageW(const MSG*);
API void PostQuitMessage(int);
API BOOL PostMessageW(HWND,UINT,WPARAM,LPARAM);
API LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
API LRESULT SetTimer(HWND,UINT_PTR,UINT,void*);
API BOOL KillTimer(HWND,UINT_PTR);
API BOOL GetClientRect(HWND,RECT*);
API BOOL FillRect(HDC,const RECT*,HBRUSH);
API HDC BeginPaint(HWND,PAINTSTRUCT*);
API BOOL EndPaint(HWND,const PAINTSTRUCT*);
API int DrawTextW(HDC,LPCWSTR,int,RECT*,UINT);
API int GetDlgCtrlID(HWND);
API BOOL InvalidateRect(HWND,const RECT*,BOOL);
API BOOL DrawFocusRect(HDC,const RECT*);
API HDC GetDC(HWND);
API int ReleaseDC(HWND,HDC);
API int GetDeviceCaps(HDC,int);
API int MulDiv(int,int,int);
API BOOL SetWindowTextW(HWND,LPCWSTR);
API int GetWindowTextW(HWND,LPWSTR,int);
API HWND SetFocus(HWND);
API int MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT);
API BOOL GetCursorPos(POINT*);
API HMENU CreatePopupMenu(void);
API BOOL AppendMenuW(HMENU,UINT,UINT_PTR,LPCWSTR);
API UINT TrackPopupMenu(HMENU,UINT,int,int,int,HWND,const RECT*);
API BOOL DestroyMenu(HMENU);
API HHOOK SetWindowsHookExW(int,LRESULT (*)(int,WPARAM,LPARAM),HINSTANCE,DWORD);
API LRESULT CallNextHookEx(HHOOK,int,WPARAM,LPARAM);
API BOOL UnhookWindowsHookEx(HHOOK);
API UINT RegisterWindowMessageW(LPCWSTR);
API BOOL Shell_NotifyIconW(DWORD,NOTIFYICONDATAW*);
API HFONT CreateFontW(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR);
API HBRUSH CreateSolidBrush(COLORREF);
API BOOL DeleteObject(HGDIOBJ);
API COLORREF SetBkColor(HDC,COLORREF);
API COLORREF SetTextColor(HDC,COLORREF);
API int SetBkMode(HDC,int);
API HGDIOBJ SelectObject(HDC,HGDIOBJ);
API HGDIOBJ CreatePen(int,int,COLORREF);
API BOOL RoundRect(HDC,int,int,int,int,int,int);
API BOOL Ellipse(HDC,int,int,int,int);
API BOOL MoveToEx(HDC,int,int,POINT*);
API BOOL LineTo(HDC,int,int);
API LONG DwmSetWindowAttribute(HWND,DWORD,const void*,DWORD);
API LONG RegOpenKeyExW(HKEY,LPCWSTR,DWORD,DWORD,HKEY*);
API LONG RegQueryValueExW(HKEY,LPCWSTR,DWORD*,DWORD*,BYTE*,DWORD*);
API LONG RegCreateKeyExW(HKEY,LPCWSTR,DWORD,LPWSTR,DWORD,DWORD,void*,HKEY*,DWORD*);
API LONG RegSetValueExW(HKEY,LPCWSTR,DWORD,DWORD,const BYTE*,DWORD);
API LONG RegDeleteValueW(HKEY,LPCWSTR);
API LONG RegCloseKey(HKEY);

#endif
