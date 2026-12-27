#ifndef MAT_H_
#define MAT_H_

#include <stdint.h>
#include<stdio.h>

typedef struct{
  size_t rows,cols;
  float* data;
}Mat;

void mat_print(Mat m);
void mat_mul(Mat c, Mat a, Mat b);

#endif // !MAT_H_
