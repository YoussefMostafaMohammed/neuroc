#ifndef RNG_H_
#define RNG_H_

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define PCG32_INITIALIZER \
    { 0x853c49e6748fea9bULL, 0xda3e39cb94b95bdbULL }

typedef struct
{
    uint64_t state;
    uint64_t inc;
} pcg32_random_t;

extern pcg32_random_t pcg32_global;

/* Function declarations */
uint32_t pcg32_random_r(pcg32_random_t *rng);

/* Inline functions */
static inline uint32_t rand_u(void)
{
    return pcg32_random_r(&pcg32_global);
}

static inline void pcg32_srandom_r(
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

inline float u_to_f(uint32_t u){
  return (u >> 8) * 0x1.0p-24f;
}

inline float rand_f(void)
{
    return u_to_f(pcg32_random_r(&pcg32_global));
}

/* Public API */
void rng_seed(uint64_t seed, uint64_t seq);
float rand_norm_n(size_t rounds);

#endif
