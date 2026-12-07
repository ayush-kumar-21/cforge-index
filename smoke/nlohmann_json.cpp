#include <nlohmann/json.hpp>
int main(){ auto j=nlohmann::json::parse("{\"a\":[1,2]}"); return j["a"].size()!=2; }
