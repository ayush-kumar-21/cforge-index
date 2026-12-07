#include <utf8.h>
#include <string>
int main(){ std::string s="h\xc3\xa9"; return utf8::distance(s.begin(),s.end())!=2; }
