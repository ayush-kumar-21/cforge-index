#include <simdjson.h>
#include <iostream>
int main() {
  std::cerr << "implementation: " << simdjson::get_active_implementation()->name() << std::endl;
  simdjson::ondemand::parser parser;
  simdjson::padded_string json = simdjson::padded_string(std::string_view(R"({"a":[1,2,3]})"));
  std::cerr << "parsing" << std::endl;
  auto doc = parser.iterate(json);
  int64_t n = 0;
  for (auto v : doc["a"].get_array()) n += v.get_int64();
  std::cerr << "sum " << n << std::endl;
  return n != 6;
}
