#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>
int main() {
  rapidjson::Document d;
  d.Parse("{\"a\":[1,2,3]}");
  rapidjson::StringBuffer b;
  rapidjson::Writer<rapidjson::StringBuffer> w(b);
  d.Accept(w);
  return d.HasParseError() || d["a"].Size() != 3 || b.GetSize() == 0;
}
