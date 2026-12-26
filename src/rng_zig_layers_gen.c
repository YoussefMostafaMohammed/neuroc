#include "rng.h"
#include <stdio.h>
#define X_LIMIT  64.0
#define Y_LIMIT 1.0
#define RNG_LAYER_COUNT (1<<RNG_ZIGGURATE_LAYER_BITS)
#define RNG_SEARCH_ROUNDS (1<<RNG_SEARCH_ROUNDS_BITS)

int main(void){
  double lay_xs_loc[(RNG_LAYER_COUNT + 1)]={X_LIMIT};
  double lay_ys_loc[(RNG_LAYER_COUNT + 1)]={0.0}; 

  double areaMin = 0.0 , areaMax = X_LIMIT * Y_LIMIT;
  for(size_t i=0; i < RNG_SEARCH_ROUNDS; i++) 
  {
    lay_xs_loc[0] = X_LIMIT;
    lay_ys_loc[0] = 0.0;
    double area = (areaMax + areaMin) * 0.5;
    double final_height=0.0;
    for(size_t j=0;j<RNG_LAYER_COUNT;j++){
      double layer_width=lay_xs_loc[j];
      double layer_height=area/layer_width;
      final_height=lay_ys_loc[j]+layer_height;
      if(final_height>=Y_LIMIT)
      {
        break;
      }
      lay_ys_loc[j+1]=final_height; 
      lay_xs_loc[j+1]= prob_dens_inv(lay_ys_loc[j+1]);
    }
    if(final_height>Y_LIMIT){
      areaMax=area;
    }else{ 
      areaMin=area;
    }
  }
  lay_xs_loc[256] = 0.0;
  lay_ys_loc[256] = 1.0;

  printf("const float lay_xs[]={\n");
  for(size_t i =0 ;i<=RNG_LAYER_COUNT;i++){
    printf("%a,\n",(float)lay_xs_loc[i]);
  }
  printf("};\n");
  printf("const float lay_ys[]={\n");
  for(size_t i =0 ;i<=RNG_LAYER_COUNT;i++){
    printf("%a,\n",(float)lay_ys_loc[i]);
  }
  printf("};\n");
 return 0 ;
}

