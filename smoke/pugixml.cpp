#include <pugixml.hpp>
int main(){ pugi::xml_document d; return !d.load_string("<a><b/></a>") || !d.child("a").child("b"); }
