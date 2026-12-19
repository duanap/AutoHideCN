#include "config.h"
#include "validation.h"
#include "text.h"

static void path_append(WCHAR *p,UINT cap,const WCHAR*name) {
  UINT n=wlen(p); if(n && p[n-1]!=L'\\' && p[n-1]!=L'/')wappend(p,cap,L"\\");wappend(p,cap,name);
}
static void exe_folder(WCHAR*out,UINT cap) {
  UINT n=GetModuleFileNameW(0,out,cap),i;
  if(!n || n>=cap){wcopy(out,cap,L".");return;}
  for(i=n;i>0;i--){if(out[i-1]==L'\\' || out[i-1]==L'/'){out[i-1]=0;return;}}
  wcopy(out,cap,L".");
}
APP_INTERNAL void appdata_file(WCHAR*out,UINT cap,BOOL create) {
  WCHAR folder[1024];DWORD n=GetEnvironmentVariableW(L"APPDATA",folder,COUNT(folder));
  if(!n || n>=COUNT(folder)){exe_folder(folder,COUNT(folder));}
  else {path_append(folder,COUNT(folder),L"AutoHideCN");if(create)CreateDirectoryW(folder,0);}
  wcopy(out,cap,folder);path_append(out,cap,L"AutoHideCN.ini");
}
static void locate_settings(void) {
  static WCHAR portable[1024],roaming[1024];
  FILE_ATTRIBUTES local_info={0},roaming_info={0};BOOL local_exists,roaming_exists,local_valid,roaming_valid;
  WCHAR value[32];
  exe_folder(portable,COUNT(portable));path_append(portable,COUNT(portable),L"AutoHideCN.ini");
  appdata_file(roaming,COUNT(roaming),0);
  local_exists=GetFileAttributesExW(portable,0,&local_info);
  roaming_exists=GetFileAttributesExW(roaming,0,&roaming_info);
  GetPrivateProfileStringW(config_section,L"seconds",L"",value,COUNT(value),portable);local_valid=parse_seconds(value)>0;
  GetPrivateProfileStringW(config_section,L"seconds",L"",value,COUNT(value),roaming);roaming_valid=parse_seconds(value)>0;
  /* A writable APPDATA fallback must remain authoritative on the next run,
   * even when a stale, read-only portable INI is still beside the EXE. */
  if(roaming_exists && (!local_exists || (roaming_valid && !local_valid) ||
     (local_valid==roaming_valid && (roaming_info.write[1]>local_info.write[1] ||
     (roaming_info.write[1]==local_info.write[1] && roaming_info.write[0]>local_info.write[0])))))
    wcopy(ini_file,COUNT(ini_file),roaming);
  else wcopy(ini_file,COUNT(ini_file),portable);
}
static int load_int(const WCHAR*name,int fallback) {return (int)GetPrivateProfileIntW(config_section,name,fallback,ini_file);}
APP_INTERNAL void load_settings(void) {
  WCHAR value[32];locate_settings();enabled=load_int(L"enabled",1)!=0;
  GetPrivateProfileStringW(config_section,L"seconds",L"",value,COUNT(value),ini_file);seconds=parse_seconds(value);
  if(seconds<1 || seconds>10800)seconds=5;
  double_click_toggle=load_int(L"double_click_toggle",1)!=0;
  start_minimized=load_int(L"start_minimized",0)!=0;
  always_on_top=load_int(L"always_on_top",0)!=0;
}
/* Stage a complete INI beside the destination and atomically replace it. Existing
 * unrelated sections survive; retired keys are removed from Config. */
APP_INTERNAL BOOL write_settings_from(LPCWSTR path,LPCWSTR source,int delay,BOOL auto_hide,BOOL toggle,BOOL minimized,BOOL topmost) {
  WCHAR temp[1100],number[24]; BOOL ok;
  wcopy(temp,COUNT(temp),path);wappend(temp,COUNT(temp),L".tmp");
  if(GetFileAttributesW(source)!=INVALID_FILE_ATTRIBUTES){
    if(!CopyFileW(source,temp,FALSE))return 0;
    if(!SetFileAttributesW(temp,0x80u)){DeleteFileW(temp);return 0;}
  }
  else DeleteFileW(temp);
  ok=WritePrivateProfileStringW(config_section,0,0,temp);
  wnum(number,COUNT(number),(UINT)delay);
  ok=WritePrivateProfileStringW(config_section,L"seconds",number,temp)&&ok;
  ok=WritePrivateProfileStringW(config_section,L"enabled",auto_hide?L"1":L"0",temp)&&ok;
  ok=WritePrivateProfileStringW(config_section,L"double_click_toggle",toggle?L"1":L"0",temp)&&ok;
  ok=WritePrivateProfileStringW(config_section,L"start_minimized",minimized?L"1":L"0",temp)&&ok;
  ok=WritePrivateProfileStringW(config_section,L"always_on_top",topmost?L"1":L"0",temp)&&ok;
  /* The cache-flush form may return zero even after all writes succeeded. */
  WritePrivateProfileStringW(0,0,0,temp);
  if(ok)ok=MoveFileExW(temp,path,0x1u|0x8u); /* REPLACE_EXISTING | WRITE_THROUGH */
  if(!ok)DeleteFileW(temp);
  return ok;
}
APP_INTERNAL BOOL write_settings_at(LPCWSTR path,int delay,BOOL auto_hide,BOOL toggle,BOOL minimized,BOOL topmost) {
  return write_settings_from(path,path,delay,auto_hide,toggle,minimized,topmost);
}
APP_INTERNAL BOOL startup_enabled(void) {
  HKEY key=0; LONG result;
  if(RegOpenKeyExW(HKEY_CURRENT_USER,run_path,0,KEY_QUERY_VALUE,&key)!=0)return 0;
  result=RegQueryValueExW(key,run_name,0,0,0,0);RegCloseKey(key);return result==0;
}
APP_INTERNAL BOOL set_startup(BOOL wanted) {
  HKEY key=0; LONG result;
  if(RegCreateKeyExW(HKEY_CURRENT_USER,run_path,0,0,0,KEY_SET_VALUE,0,&key,0)!=0)return 0;
  if(wanted){
    static WCHAR cmd[1024]; wcopy(cmd,COUNT(cmd),L"\"");
    {static WCHAR exepath[900];GetModuleFileNameW(0,exepath,COUNT(exepath));wappend(cmd,COUNT(cmd),exepath);}
    wappend(cmd,COUNT(cmd),L"\"");
    result=RegSetValueExW(key,run_name,0,REG_SZ,(const BYTE*)cmd,(DWORD)((wlen(cmd)+1)*sizeof(WCHAR)));
  }else{result=RegDeleteValueW(key,run_name);if(result==ERROR_FILE_NOT_FOUND)result=0;}
  RegCloseKey(key);return result==0;
}
