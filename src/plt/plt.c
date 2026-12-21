#include <stdlib.h>
#include <stdio.h>
#include "plt.h"

const char *blocks[9]={" ", "\u2581", "\u2582", "\u2583", "\u2584", "\u2585", "\u2586", "\u2587", "\u2588"};

void plot_hist(float * data,size_t len, size_t rows, size_t cols){
  size_t block_count = sizeof(blocks) / sizeof(*blocks)-1;
  size_t buckets[cols]={};
  size_t bucket_max=0;

  float minData=data[0], maxData=data[0];
  for(size_t i=0; i < len; i++){
    if(data[i]>maxData)maxData=data[i];
    if(data[i]<minData)minData=data[i];
  }

  float dataRnage_inv= 1.0f/(maxData - minData);
  // frequency array
  for(size_t i=0; i < len; i++){
    size_t bucket_idx = (data[i] - minData) * dataRnage_inv * cols; 
    bucket_idx = (bucket_idx > cols - 1)? cols - 1 : bucket_idx;
    buckets[bucket_idx]++;
    if(buckets[bucket_idx]>bucket_max)bucket_max=buckets[bucket_idx];
  }

  // scaleing buckets with the rows as percentage
  for(size_t i=0; i < cols; i++){
    buckets[i] = (buckets[i] * rows * block_count) / bucket_max;
  }

  // print the histogram plot 
  for(size_t i=0; i < rows; ++i){
    size_t height = (rows - i) * block_count;
    for(size_t j=0; j < cols; ++j){
      int block_idx = buckets[j] - height;
      block_idx = (block_idx<=0)? 0: block_idx;
      block_idx = (block_idx>= (int)block_count)? (int)block_count: block_idx;
      printf("%s",blocks[block_idx]);
    }
    printf("\n");
  }
}
