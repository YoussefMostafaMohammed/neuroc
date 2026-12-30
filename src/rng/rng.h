#ifndef _RNG_H_
#define _RNG_H_

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "flt.h"
#define RNG_ZIGGURATE_LAYER_BITS 8
#define RNG_SEARCH_ROUNDS_BITS 6
#define RNG_SIGN_BIT 1
#define RNG_RANDOM_FLOAT_MASK(roll) (roll >> (RNG_ZIGGURATE_LAYER_BITS+1))
#define RNG_RANDOM_LAYER_MASK(roll) (roll >> 1) & ((1 << RNG_ZIGGURATE_LAYER_BITS)-1)
#define RNG_RANDOM_SIGN_MASK(roll) (roll << 31)


extern const float lay_xs[];
extern const float lay_ys[];

#define PCG32_INITIALIZER \
    { 0x853c49e6748fea9bULL, 0xda3e39cb94b95bdbULL }

typedef struct
{
    uint64_t state;
    uint64_t inc;
} pcg32_random_t;

extern pcg32_random_t pcg32_global;

static inline uint32_t pcg32_random_r(pcg32_random_t *rng)
{
    uint64_t oldstate = rng->state;
    // Advance internal state
    rng->state = oldstate * 6364136223846793005ULL + (rng->inc | 1);
    // Calculate output function (XSH RR), uses old state for max ILP
    uint32_t xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
    uint32_t rot = oldstate >> 59u;
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}
/* Inline functions */
static inline uint32_t rand_u(void)
{
    return pcg32_random_r(&pcg32_global);
}

void pcg32_srandom_r(
    pcg32_random_t *rng,
    uint64_t initstate,
    uint64_t initseq);
static inline float u_to_f(uint32_t u){
  return (u >> 8) * 0x1.0p-24f;
}


static inline float rand_f(void)
{
    return u_to_f(pcg32_random_r(&pcg32_global));
}
static inline float prob_dens(float x){
  return  expf( -0.5f * x * x);
}

static inline float prob_dens_inv(float y)
{
    return sqrtf(-2.0f * logf(y));
}

static inline float rng_norm(void){
  Bits x;
  while(1){
    uint32_t roll=pcg32_random_r(&pcg32_global); 
    uint32_t layer_idx = RNG_RANDOM_LAYER_MASK(roll);
    x.f = RNG_RANDOM_FLOAT_MASK(roll)* 0x1.0p-23f * lay_xs[layer_idx];
    if(x.f>lay_xs[layer_idx+1]){
      float layer_height=lay_ys[layer_idx + 1] - lay_ys[layer_idx];
      float y = lay_ys[layer_idx] + rand_f() * layer_height;
      if(y>prob_dens(x.f)){
        continue; 
      }
    } 
    x.u |= RNG_RANDOM_SIGN_MASK(roll);
    return x.f;
  }
}
static inline float rand_norm_n(size_t rounds)
{
  float result=0.0f;
  for (size_t i = 0; i < rounds; i++)
    result += rand_f();
  return (result - (rounds * 0.5f)) * sqrtf(12.0f / rounds);
}
/* Public API */
void rng_seed(uint64_t seed, uint64_t seq);

#endif
