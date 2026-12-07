#include <entt/entt.hpp>
int main(){ entt::registry r; auto e=r.create(); r.emplace<int>(e,5); return r.get<int>(e)!=5; }
