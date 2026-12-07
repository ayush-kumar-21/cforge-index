#include <fast_float/fast_float.h>
#include <cstring>
int main(){ const char* s="3.25"; double x=0; auto r=fast_float::from_chars(s,s+strlen(s),x); return r.ec!=std::errc()||x!=3.25; }
