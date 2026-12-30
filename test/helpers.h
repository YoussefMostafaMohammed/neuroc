#ifndef _TEST_HELPER_H_
#define _TEST_HELPER_H_

#include "mat.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

static inline bool mat_eq(Mat result,Mat expected){
  if(expected.rows!=result.rows) {
    printf("Rows mismatch (Result: %zu != Expected: %zu)\n",result.rows,expected.rows);
    return false;  
  }
  if(expected.cols!=result.cols) {
    printf("Cols mismatch (Result: %zu != Expected: %zu)\n",result.cols,expected.cols);
    return false; 
  }
  for(size_t idx=0; idx<result.rows*result.cols; idx++){ 
    if(result.data[idx]!=expected.data[idx])
    {
      printf("Result:\n");
      mat_print(result);
      printf("Expected:\n");
      mat_print(expected);
      printf("Data mismatch @%zu (Result: %f != Expected: %f)\n",idx,result.data[idx],expected.data[idx]);
      return false;
    }
  }
  return true;
}

#endif
