#include "rng.h"

pcg32_random_t pcg32_global = PCG32_INITIALIZER;

float uint32_max_inv = 1.0f / (UINT32_MAX + 1.0f);

void pcg32_srandom_r(
    pcg32_random_t *rng,
    uint64_t initstate,
    uint64_t initseq)
{
    rng->state = 0U;
    rng->inc = (initseq << 1u) | 1u;

    pcg32_random_r(rng);

    rng->state += initstate;

    pcg32_random_r(rng);
}

void rng_seed(uint64_t seed, uint64_t seq)
{
    pcg32_srandom_r(&pcg32_global, seed, seq);
}


