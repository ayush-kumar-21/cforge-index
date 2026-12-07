#include <spdlog/spdlog.h>
#include <spdlog/sinks/null_sink.h>
int main(){ auto l=std::make_shared<spdlog::logger>("t",std::make_shared<spdlog::sinks::null_sink_mt>()); l->info("x {}",1); return 0; }
