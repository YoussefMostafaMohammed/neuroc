#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "rng.h"
#include "plt.h"
#include "flt.h"

#define SAMPLE_LEN 1000000
float buffer[SAMPLE_LEN] = {};

int main()
{
  // srand(time(NULL));
  rng_seed(time(NULL),1);
  double mean=0.0f;
  float min=0.5,max=0.5;

  for (int i = 0; i < SAMPLE_LEN; i++)
  {
    buffer[i] = rand_f();
    mean+=buffer[i];
    min=(buffer[i]<min) ? buffer[i]:min;
    max=(buffer[i]>max) ? buffer[i]:max;
  }

  mean/=SAMPLE_LEN;

  double var=0.0f, dev, std;
  for (int i = 0; i < SAMPLE_LEN; i++)
  {
    dev=buffer[i]-mean;
    var+=(dev*dev);
  }

  var/=SAMPLE_LEN;
  std=sqrtf(var);
  plot_hist(buffer, SAMPLE_LEN, 8, 80);
  printf("range = [%0.12f %0.12f] ,mean= %0.3f\n",min,max,mean);
  printf("var= %0.3f\n",var);
  printf("std= %0.3f\n",std);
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
