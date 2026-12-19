#include <yaml-cpp/yaml.h>
int main() {
  YAML::Node n = YAML::Load("a: [1, 2]\nb: hello\n");
  YAML::Emitter e;
  e << n;
  return n["a"].size() != 2 || n["b"].as<std::string>() != "hello" || !e.good();
}
