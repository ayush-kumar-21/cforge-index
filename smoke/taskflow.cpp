#include <taskflow/taskflow.hpp>
int main(){ tf::Executor e; tf::Taskflow f; int x=0; auto a=f.emplace([&]{x=2;}); auto b=f.emplace([&]{x*=3;}); a.precede(b); e.run(f).wait(); return x!=6; }
