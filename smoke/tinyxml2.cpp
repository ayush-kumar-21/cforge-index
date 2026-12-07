#include <tinyxml2.h>
int main(){ tinyxml2::XMLDocument d; return d.Parse("<a><b/></a>")!=tinyxml2::XML_SUCCESS; }
