#include <brotli/encode.h>
#include <brotli/decode.h>
#include <cstring>
int main(){ const char s[]="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"; unsigned char c[256],d[64]; size_t cn=sizeof c,dn=sizeof d;
 if(!BrotliEncoderCompress(5,22,BROTLI_MODE_GENERIC,sizeof s,(const unsigned char*)s,&cn,c)) return 1;
 if(BrotliDecoderDecompress(cn,c,&dn,d)!=BROTLI_DECODER_RESULT_SUCCESS) return 2; return dn!=sizeof s||memcmp(s,d,sizeof s); }
