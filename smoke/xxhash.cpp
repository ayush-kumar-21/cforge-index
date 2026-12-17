#include <xxhash.h>
int main(){ return XXH64("abc",3,0)!=XXH64("abc",3,0) || XXH32("",0,0)!=0x02CC5D05u; }
