#include <date/date.h>
int main(){ using namespace date; auto d = 2024_y/February/29; return !d.ok(); }
