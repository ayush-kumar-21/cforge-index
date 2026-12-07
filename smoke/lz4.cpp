#include <lz4.h>
#include <cstring>
int main(){ const char s[]="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"; char c[128],d[64];
 int n=LZ4_compress_default(s,c,sizeof s,sizeof c); int m=LZ4_decompress_safe(c,d,n,sizeof d);
 return !(n>0&&m==(int)sizeof s&&!memcmp(s,d,sizeof s)); }
