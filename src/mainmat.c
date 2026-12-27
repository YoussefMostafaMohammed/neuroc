#include "mat.h"
#include "rng.h"
#include <time.h>
#include <stdlib.h>

#define MAT_SIZE 512

static uint64_t now_ns(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ULL
  + (uint64_t)ts.tv_nsec;
}

int main(void){
  rng_seed(time(NULL),1);
  float *mat_data=malloc(MAT_SIZE*MAT_SIZE*3*sizeof(*mat_data));
  Mat a={.rows=MAT_SIZE,.cols=MAT_SIZE,.data=mat_data};
  Mat b={.rows=MAT_SIZE,.cols=MAT_SIZE,.data=mat_data+(1*MAT_SIZE*MAT_SIZE)};
  Mat c={.rows=MAT_SIZE,.cols=MAT_SIZE,.data=mat_data+(2*MAT_SIZE*MAT_SIZE)};
  mat_fun(a,rng_norm);
  mat_fun(b,rng_norm);
  uint64_t start=now_ns();
  mat_mul(c,  a, b);
  printf("%lf",(now_ns()-start)/1e9);
  free(mat_data);
  return 0;
}
