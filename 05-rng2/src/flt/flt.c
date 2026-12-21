#include <stdio.h>
#include <stdint.h>
#include "flt.h"

void float_print_bits(float f){
  Bits bits={.f=f};
  printf("f:%+16.12f --> ",f);
  for(size_t i=0;i<32;++i){
    if(!(i%8))printf(" ");
    if(i==0)printf(FG_YEL);
    else if(i > 0 && i < 9 )printf(FG_RED);
    else printf(FG_CYAN);
    size_t bit_idx = 31-i;
    uint32_t u_bit = (bits.u>>bit_idx) & 1u;
    printf("%u",u_bit);
  }
  printf(RESET"\n");
}

