#include "text.h"

APP_INTERNAL UINT wlen(const WCHAR *s) { UINT n=0; if(s) while(s[n]) n++; return n; }
APP_INTERNAL BOOL weq(const WCHAR*a,const WCHAR*b) { UINT n=0; if(!a || !b) return a==b; for(;;n++){ if(a[n]!=b[n]) return 0; if(!a[n])return 1;} }
APP_INTERNAL void wcopy(WCHAR *d,UINT cap,const WCHAR*s) { UINT i=0; if(!cap)return; if(s)for(;i+1<cap && s[i];i++)d[i]=s[i]; d[i]=0; }
APP_INTERNAL void wappend(WCHAR*d,UINT cap,const WCHAR*s) { UINT n=wlen(d); if(n<cap)wcopy(d+n,cap-n,s); }
APP_INTERNAL void wnum(WCHAR*d,UINT cap,unsigned value) {
  WCHAR b[22]; UINT i=0,j=0; do{ b[i++]=(WCHAR)(L'0'+value%10);value/=10;}while(value && i<COUNT(b));
  if(cap==0)return;
  while(i && j+1<cap)d[j++]=b[--i];
  d[j]=0;
}
