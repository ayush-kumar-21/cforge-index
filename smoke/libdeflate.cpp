#include <libdeflate.h>
#include <cstring>
int main(){ const char in[]="hello hello hello"; char z[64], out[64]; auto c=libdeflate_alloc_compressor(6); size_t n=libdeflate_zlib_compress(c,in,sizeof in,z,sizeof z); auto d=libdeflate_alloc_decompressor(); size_t m=0; auto r=libdeflate_zlib_decompress(d,z,n,out,sizeof out,&m); libdeflate_free_compressor(c); libdeflate_free_decompressor(d); return !(n && r==LIBDEFLATE_SUCCESS && m==sizeof in && !std::strcmp(in,out)); }
