#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/sha256.h>
int main() {
  unsigned char h[32], r[16];
  mbedtls_entropy_context e;
  mbedtls_ctr_drbg_context d;
  mbedtls_entropy_init(&e);
  mbedtls_ctr_drbg_init(&d);
  int bad = mbedtls_sha256(reinterpret_cast<const unsigned char *>("abc"), 3, h, 0) || h[0] != 0xba ||
            mbedtls_ctr_drbg_seed(&d, mbedtls_entropy_func, &e, nullptr, 0) || mbedtls_ctr_drbg_random(&d, r, sizeof r);
  mbedtls_ctr_drbg_free(&d);
  mbedtls_entropy_free(&e);
  return bad;
}
