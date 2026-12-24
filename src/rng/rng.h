#ifndef RNG_H_
#define RNG_H_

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
static inline float prob_dens(float x){
  return  expf( -0.5 * x * x);
}

static inline float prob_dens_inv(float y)
{
    return sqrtf(-2.0f * logf(y));
}

static inline double rng_norm(void){
  Bits x;
  while(1){
    uint32_t roll=pcg32_random_r(&pcg32_global); 
    uint32_t layer_idx = RNG_RANDOM_LAYER_MASK(roll);
    x.f = RNG_RANDOM_FLOAT_MASK(roll)* 0x1.0p-23f * lay_xs[layer_idx];
    if(x.f<lay_xs[layer_idx+1]){
      x.u |= RNG_RANDOM_SIGN_MASK(roll);
      return x.f ;
    } 
    float layer_height=lay_ys[layer_idx + 1] - lay_ys[layer_idx];
    float y = lay_ys[layer_idx] + rand_f() * layer_height;
    if(y<prob_dens(x.f)){
      x.u |= RNG_RANDOM_SIGN_MASK(roll);
      return x.f;
    }
  }
}

/* Public API */
void rng_seed(uint64_t seed, uint64_t seq);
float rand_norm_n(size_t rounds);

#endif
