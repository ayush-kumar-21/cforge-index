#include <cxxopts.hpp>
int main(){ cxxopts::Options o("t"); o.add_options()("n",".",cxxopts::value<int>()); const char* v[]={"t","-n","3"}; auto r=o.parse(3,v); return r["n"].as<int>()!=3; }
