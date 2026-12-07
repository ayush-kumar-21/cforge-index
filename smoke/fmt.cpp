#include <fmt/format.h>
#include <string>
int main(){ return fmt::format("{}-{}", 1, "x")!="1-x"; }
