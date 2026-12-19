#include "../app.h"

/* Compiler-generated zero initialization helper; no external CRT dependency. */
#if defined(__clang__)
__attribute__((optnone,noinline))
#else
__declspec(noinline)
#endif
void *memset(void *p,int value,unsigned long long count) {
  volatile BYTE *d=(volatile BYTE*)p;
  unsigned long long i;for(i=0;i<count;i++)d[i]=(BYTE)value;
  return p;
}
