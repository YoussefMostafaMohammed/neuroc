#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>
#include <time.h>
#include "rng.h"
#include "plt.h"
#include "flt.h"
#include <math.h>

#define SAMPLE_LEN (10 * 1000 * 1000)
float buffer[SAMPLE_LEN] = {};
#define BEST_OF_N 4
struct timespec start_time;
struct timespec end_time;

static uint64_t now_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL
         + (uint64_t)ts.tv_nsec;
}
int main()
{
  rng_seed(time(NULL),1);
  double mean = 0.0, min = 0.5 , max = 0.5 ;
 
  uint64_t best_time_ns = UINT64_MAX;

  for (size_t i = 0; i < BEST_OF_N; ++i)
  {
    uint64_t start = now_ns();
    for (size_t j = 0; j < SAMPLE_LEN; ++j)
    {
        buffer[j] = rng_norm();
    }

    uint64_t elapsed = now_ns() - start;

    if (elapsed < best_time_ns)
        best_time_ns = elapsed;
  }

double ns_per_sample =
    (double)best_time_ns / SAMPLE_LEN;

printf("sample time: %.3f ns\n", ns_per_sample);

  for (size_t i = 0; i < SAMPLE_LEN; i++)
  {
    mean+=buffer[i];
    min=(buffer[i]<min) ? buffer[i]:min;
    max=(buffer[i]>max) ? buffer[i]:max;
  }

  mean/=SAMPLE_LEN;

  double var = 0.0, dev=0.0, std=0.0, kur=0.0,devsqr=0.0;
  for (size_t i = 0; i < SAMPLE_LEN; i++)
  {
    dev=buffer[i]-mean;
    devsqr=dev*dev;
    var+=devsqr;
    kur+=(devsqr*devsqr);
  }

  var/=SAMPLE_LEN;
  kur/=SAMPLE_LEN;
  kur = (kur / (var * var)) - 3.0;

  std=sqrtf(var);

  plot_hist(buffer, SAMPLE_LEN, 16,60);
  printf("range = [%0.12f %0.12f] ,mean= %0.3f\n",min,max,mean);
  printf("var= %0.4f\n",var);
  printf("std= %0.4f\n",std);
  printf("kur= %0.4f\n",kur);
  printf("***************************************************************\n"); 
  
  uint32_t u=(1<<9)+14;
  float f=u_to_f(u);
  
  float_print_bits(f);
  f=u_to_f(u);
  float_print_bits(f);
  printf("*******************************Min Step Size***************************\n");
  Bits bits={.f=1.0f};
  bits.u-=1;
  float_print_bits(bits.f);
  f=u_to_f(bits.u);
  float_print_bits(f);

  return 0;
}
