#include <assert.h>

void test_that_fails(void){
  assert(1);
  return;
}

int main(){

  test_that_fails();
  return 0;
}
