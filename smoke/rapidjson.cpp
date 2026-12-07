#include <rapidjson/document.h>
int main(){ rapidjson::Document d; d.Parse("{\"a\":1}"); return d.HasParseError()||d["a"].GetInt()!=1; }
