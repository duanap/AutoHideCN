#include "validation.h"

APP_INTERNAL int parse_seconds(const WCHAR*text) {
  int x=0,i=0,any=0;
  while(text[i]>=L'0' && text[i]<=L'9'){
    any=1;x=x*10+(int)(text[i]-L'0');if(x>10800)return -1;i++;
  }
  return any && !text[i] && x>=1?x:-1;
}
APP_INTERNAL BOOL digits_only(LPCWSTR text) {
  UINT i=0;if(!text)return 0;
  while(text[i]){if(text[i]<L'0' || text[i]>L'9' || i>=5)return 0;i++;}return 1;
}
