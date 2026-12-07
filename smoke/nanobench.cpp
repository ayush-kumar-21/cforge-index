#define ANKERL_NANOBENCH_IMPLEMENT
#include <nanobench.h>
int main(){ ankerl::nanobench::Bench b; b.minEpochIterations(1).epochs(1).output(nullptr); int x=0; b.run("t",[&]{++x;}); return x==0; }
