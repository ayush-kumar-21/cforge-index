#include <png.h>
#include <cstring>
int main(){ unsigned char sig[8]={0x89,'P','N','G',0x0d,0x0a,0x1a,0x0a};
  if(png_sig_cmp(sig,0,8)!=0) return 1;
  png_structp p=png_create_read_struct(PNG_LIBPNG_VER_STRING,nullptr,nullptr,nullptr);
  if(!p) return 2; png_infop i=png_create_info_struct(p); if(!i) return 3;
  png_destroy_read_struct(&p,&i,nullptr); return std::strlen(png_get_libpng_ver(nullptr))==0; }
