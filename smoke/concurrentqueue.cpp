#include <concurrentqueue.h>
int main(){ moodycamel::ConcurrentQueue<int> q; q.enqueue(4); int v=0; return !(q.try_dequeue(v)&&v==4); }
