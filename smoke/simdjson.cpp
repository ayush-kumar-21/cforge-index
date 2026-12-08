#include <simdjson.h>
#include <string>
#include <string_view>
// Longer than one 64-byte SIMD block, so the vector parsing path really runs.
int main(){
  std::string s="{\"a\":7,\"b\":[";
  for(int i=0;i<60;i++){ s+=std::to_string(i*1111); s+=(i<59?",":""); }
  s+="]}";
  simdjson::ondemand::parser p;
  simdjson::padded_string j(std::string_view{s});
  auto d=p.iterate(j);
  int64_t v=d["a"].get_int64();
  size_t n=0; for(auto x: d["b"].get_array()){ (void)x; ++n; }
  return v!=7||n!=60;
}
