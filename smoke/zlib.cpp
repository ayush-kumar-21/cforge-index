#include <zlib.h>
#include <cstring>
int main(){ const char s[]="aaaaaaaaaaaaaaaaaaaaaaaaaaaa"; unsigned char c[128],d[64]; uLongf cn=sizeof c,dn=sizeof d;
 return compress(c,&cn,(const Bytef*)s,sizeof s)!=Z_OK||uncompress(d,&dn,c,cn)!=Z_OK||dn!=sizeof s||memcmp(s,d,sizeof s); }
