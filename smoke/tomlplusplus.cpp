#include <toml++/toml.hpp>
int main(){ auto t=toml::parse("a = 1"); return t["a"].value_or(0)!=1; }
