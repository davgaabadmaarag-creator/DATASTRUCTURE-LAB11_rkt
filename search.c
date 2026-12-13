#include "search.h"
#include <string.h>

/* Horner-ийн аргаар hash бодно */
uint64_t rk_hash(const unsigned char *data, size_t length)
{
    uint64_t h = 0;

    for (size_t i = 0; i < length; i++)
        h = (h * RK_BASE + data[i]) % RK_MOD;

    return h;
}

/* эхний байтыг хасаад шинэ байтыг нэмнэ */
uint64_t rk_roll(uint64_t current, unsigned char outgoing,
                 unsigned char incoming, uint64_t high_power)
{
    uint64_t out = outgoing * high_power % RK_MOD;

    /* сөрөг гарахаас сэргийлж RK_MOD нэмнэ */
    current = (current + RK_MOD - out) % RK_MOD;

    return (current * RK_BASE + incoming) % RK_MOD;
}

int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    if (m == 0 || pattern == NULL || emit == NULL || (n > 0 && text == NULL))
        return SEARCH_BAD_ARGUMENT;

    if (m > n)
        return SEARCH_OK;

    /* high_power = BASE^(m-1) % MOD */
    uint64_t high_power = 1;
    for (size_t i = 1; i < m; i++)
        high_power = high_power * RK_BASE % RK_MOD;

    uint64_t pattern_hash = rk_hash(pattern, m);
    uint64_t text_hash = rk_hash(text, m);

    for (size_t i = 0; i <= n - m; i++) {
        /* hash таарвал үнэхээр адилхан эсэхийг шалгана */
        if (text_hash == pattern_hash && memcmp(text + i, pattern, m) == 0) {
            if (emit(i, context) != 0)
                return SEARCH_OUTPUT_ERROR;
        }

        if (i < n - m)
            text_hash = rk_roll(text_hash, text[i], text[i + m], high_power);
    }

    return SEARCH_OK;
}
