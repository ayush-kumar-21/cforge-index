#include <zstd.h>
#include <cstring>
int main(){ const char s[]="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"; char c[256],d[64];
 size_t n=ZSTD_compress(c,sizeof c,s,sizeof s,1); if(ZSTD_isError(n)) return 1;
 size_t m=ZSTD_decompress(d,sizeof d,c,n); return !(m==sizeof s&&!memcmp(s,d,sizeof s)); }
