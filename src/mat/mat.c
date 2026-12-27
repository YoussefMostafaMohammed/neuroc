#include "mat.h"
#include <stddef.h>

void mat_print(Mat m){
  for (size_t i=0; i<m.rows; i++) {
    for (size_t j=0; j<m.cols; j++) {
      printf(" %6.2f",m.data[(i * m.cols) + j]);
     }
    printf("\n");
  }
}

void mat_mul(Mat c, Mat a, Mat b){
  if(a.cols!=b.rows) return;

  c.rows=a.rows;
  c.cols=b.cols;
  for(size_t i=0;i<c.rows;i++){
    for(size_t j=0;j<c.cols;j++){
      uint32_t c_idx=i*c.cols+j;
      c.data[c_idx]=0.0f;
      for(size_t k=0;k<a.cols;k++){
        c.data[c_idx]+=a.data[ i * a.cols + k ] * b.data[ k * b.cols  + j ];
      }
    }
  }
return;
}


void mat_fun(Mat m,float fun(void)){
  for(size_t i=0;i<m.cols*m.rows;++i){
    m.data[i]=fun();
  }
  return;
}
