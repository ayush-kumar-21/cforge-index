#include <argparse/argparse.hpp>
int main(){ argparse::ArgumentParser p("t"); p.add_argument("-n").scan<'i',int>(); p.parse_args({"t","-n","5"}); return p.get<int>("-n")!=5; }
