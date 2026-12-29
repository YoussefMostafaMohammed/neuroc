#include <assert.h>
#include <stdio.h>

void test_that_fails(void){
  puts("failed test!\n");
  assert(0);
  return;
}

int main(){

  test_that_fails();
  return 0;
}
