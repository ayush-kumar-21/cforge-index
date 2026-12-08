#include <simdjson.h>
int main(){ simdjson::ondemand::parser p; auto j=simdjson::padded_string(std::string_view("{\"a\":7}")); auto d=p.iterate(j); int64_t v=d["a"].get_int64(); return v!=7; }
