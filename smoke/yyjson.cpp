#include <yyjson.h>
int main(){ yyjson_doc* d=yyjson_read("{\"a\":5}",7,0); int v=yyjson_get_int(yyjson_obj_get(yyjson_doc_get_root(d),"a")); yyjson_doc_free(d); return v!=5; }
