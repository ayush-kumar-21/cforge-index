#include <curl/curl.h>
#include <cstdio>
#include <cstring>
int main() {
  curl_global_init(CURL_GLOBAL_DEFAULT);
  const curl_version_info_data *v = curl_version_info(CURLVERSION_NOW);
  std::fprintf(stderr, "%s ssl=%s\n", v->version, v->ssl_version ? v->ssl_version : "none");
  bool https = false;
  for (const char *const *p = v->protocols; *p; ++p)
    https = https || std::strcmp(*p, "https") == 0;
  CURL *c = curl_easy_init();
  bool ok = c && curl_easy_setopt(c, CURLOPT_URL, "https://example.com/") == CURLE_OK;
  curl_easy_cleanup(c);
  curl_global_cleanup();
  return !(https && ok);
}
