#include <assert.h>
#include "helpers.h"

void test_mat_mul_square(void){
  Mat a={.rows=2,.cols=2,.data=(float[]){1.0f,2.0f,3.0f,4.0f}};
  Mat b={.rows=2,.cols=2,.data=(float[]){4.0f,3.0f,2.0f,1.0f}};
  Mat expected={.rows=2,.cols=2,.data=(float[]){8.0f,5.0f,20.0f,13.0f}};
  Mat result={.rows=2,.cols=2,.data=(float[4]){0.0f}};
  mat_mul(result,a,b);
  assert(mat_eq(result,expected));
}

void test_mat_mul_vec(void){
  Mat a={.rows=3,.cols=1,.data=(float[]){3.0f,2.0f,1.0f}};
  Mat b={.rows=1,.cols=4,.data=(float[]){1.0f,2.0f,3.0f,4.0f}};
  Mat expected={.rows=3,.cols=4,.data=(float[]){3,6,9,12,2,4,6,8,1,2,3,4}};
  Mat result={.rows=3,.cols=4,.data=(float[12]){0.0f}};
  mat_mul(result,a,b);
  assert(mat_eq(result,expected));
}

int main(){
  setbuf(stdout, NULL);
  test_mat_mul_square();
  test_mat_mul_vec();
  return 0;
}
