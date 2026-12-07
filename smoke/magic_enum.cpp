#include <magic_enum/magic_enum.hpp>
enum class C{Red,Green};
int main(){ return magic_enum::enum_name(C::Green)!="Green"; }
