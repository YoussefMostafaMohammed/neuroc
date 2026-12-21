#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "rng.h"
#include "plt.h"
#include "flt.h"

#define SAMPLE_LEN (10 * 1000 * 1000)
#define CUTOFF 8.0f
float buffer[SAMPLE_LEN] = {};

struct timespec start_time;
struct timespec end_time;

double prob_dens(float x){
  return (1.0/sqrtf(2*(22.0/7.0))) * expf( -0.5 * x * x);
}

double rng_norm_new(void){
  while(true){
    double x = (rand_f()  * 2.0 * CUTOFF) - CUTOFF;
    double y = rand_f();
    if(y<prob_dens(x)){
      return x;
    }
  }
}

int main()
{
  rng_seed(time(NULL),1);
  double mean = 0.0f;
  float min = 0.5f, max = 0.5f;
  clock_gettime(CLOCK_MONOTONIC,&start_time);

  for (int i = 0; i < SAMPLE_LEN; i++)
  {
    buffer[i] = rng_norm_new();
  }

  clock_gettime(CLOCK_MONOTONIC,&end_time);
  double elapsed_time =
        (end_time.tv_sec - start_time.tv_sec) +
        (end_time.tv_nsec - start_time.tv_nsec) / 1e9;
  
  printf("time= %0.8f Nano second\n",elapsed_time/SAMPLE_LEN*1e9);
  for (int i = 0; i < SAMPLE_LEN; i++)
  {
    mean+=buffer[i];
    min=(buffer[i]<min) ? buffer[i]:min;
    max=(buffer[i]>max) ? buffer[i]:max;
  }

  mean/=SAMPLE_LEN;

  double var = 0.0f, dev, std, kur=0.0,devsqr=0.0;
  for (int i = 0; i < SAMPLE_LEN; i++)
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

  plot_hist(buffer, SAMPLE_LEN, 8, 80);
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
