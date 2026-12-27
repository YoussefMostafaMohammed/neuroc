#include "mat.h"


int main(void){
  Mat a={.rows=2,.cols=2,.data=(float[]){1.0f,2.0f,3.0f,4.0f}};
  Mat b={.rows=2,.cols=2,.data=(float[]){4,3,2,1}};
  Mat c={.rows=2,.cols=2,.data=(float[4]){0}};
  mat_print(a);
  mat_print(b);
  mat_mul(c,  a, b);
  mat_print(c);
  return 0;
}
