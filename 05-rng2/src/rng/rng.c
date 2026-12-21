#include "rng.h"

pcg32_random_t pcg32_global = PCG32_INITIALIZER;

float uint32_max_inv = 1.0f / (UINT32_MAX + 1.0f);

float rand_norm_n(size_t rounds)
{
  float result=0.0f;
  for (size_t i = 0; i < rounds; i++)
    result += rand_f();
  return (result - (rounds * 0.5f)) * sqrtf(12.0f / rounds);
}

void rng_seed(uint64_t seed, uint64_t seq)
{
    pcg32_srandom_r(&pcg32_global, seed, seq);
}

uint32_t pcg32_random_r(pcg32_random_t *rng)
{
    uint64_t oldstate = rng->state;
    // Advance internal state
    rng->state = oldstate * 6364136223846793005ULL + (rng->inc | 1);
    // Calculate output function (XSH RR), uses old state for max ILP
    uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
    uint32_t rot = oldstate >> 59u;
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}
