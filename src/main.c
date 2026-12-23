#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include "rng.h"
#include "plt.h"
#include "flt.h"

#define SAMPLE_LEN (10 * 1000 * 1000)
#define X_LIMIT 1.0f
#define Y_LIMIT 1.0f
#define LAYER_BITS 4
#define LAYER_COUNT (1 << LAYER_BITS)
#define SEARCH_ROUNDS 8

float buffer[SAMPLE_LEN] = {};

struct timespec start_time;
struct timespec end_time;

#if 0
float prob_dens(float x){
  return (1.0/sqrtf(2*(22.0/7.0))) * expf( -0.5 * x * x);
}
#else
float prob_dens(float x){
  return 1.0f - x;
}
float prob_dens_inv(float x){
  return 1.0f - x;
}
#endif

float lay_xs[( LAYER_COUNT + 1)]={X_LIMIT};
float lay_ys[( LAYER_COUNT + 1)]={0.0f};

void calc_layers(void){
  float areaMin = 0 , areaMax = X_LIMIT * Y_LIMIT;

  for(size_t i=0; i<SEARCH_ROUNDS; i++) 
  {
    
    float area = (areaMax + areaMin) * 0.5f;
    float final_height=0.0f; 
    for(size_t j=0;j<LAYER_COUNT;j++){

      float layer_width=lay_xs[j];
      float layer_height=area/layer_width;
      lay_ys[j+1]=lay_ys[j]+layer_height;
      lay_xs[j+1]= prob_dens_inv(lay_ys[j+1]);
      final_height=lay_ys[j+1]; 
      if(final_height>Y_LIMIT)
      {
        break;
      }
    }
    if(final_height>Y_LIMIT){
      areaMax=area;
    }else{
      areaMin=area;
    }
  }
  return;
}

double rng_norm_new(void){
  while(1){
   // double x = (rand_f()  * 2.0 * CUTOFF) - CUTOFF;
    uint32_t layer_idx = rand_u() >>  (32 - LAYER_BITS) ;
    float layer_height=lay_ys[layer_idx + 1] - lay_ys[layer_idx];
    float x = rand_f() * lay_xs[layer_idx];
    float y = lay_ys[layer_idx] + rand_f() * layer_height;
    if(y<prob_dens(x)){
      return x;
    }
  }
}

int main()

{
  calc_layers();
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

  plot_hist(buffer, SAMPLE_LEN, 16, 80);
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
