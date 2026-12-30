#ifndef _FLT_H_ 
#define _FLT_H_ 

#define ESC "\033"
#define RESET ESC "[0m"
#define FG_RED ESC "[31m"
#define FG_GRN ESC "[32m"
#define FG_YEL ESC "[33m"
#define FG_CYAN ESC "[36m"

typedef union Bits{
  float f;
  uint32_t u;
}Bits;

void float_print_bits(float f);
#endif
