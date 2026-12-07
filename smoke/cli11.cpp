#include <CLI/CLI.hpp>
int main(){ CLI::App a{"t"}; int n=0; a.add_option("-n",n); const char* v[]={"t","-n","3"}; a.parse(3,v); return n!=3; }
