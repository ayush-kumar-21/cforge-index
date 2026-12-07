#include <tl/expected.hpp>
int main(){ tl::expected<int,int> e=5; tl::expected<int,int> f=tl::make_unexpected(1); return !(e&&*e==5&&!f); }
