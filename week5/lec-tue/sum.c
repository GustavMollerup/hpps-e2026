#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(int argc, char* argv[]) {
  assert(argc == 2);
  int n = atoi(argv[1]);
  long long sum = 0;
  for (int i = 0; i < n; i++) {
    sum += i;
  }
  printf("%lld\n", sum);
}
