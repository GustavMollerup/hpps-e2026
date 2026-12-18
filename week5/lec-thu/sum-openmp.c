#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <omp.h>

int main(int argc, char* argv[]) {
  assert(argc == 2);
  int n = atoi(argv[1]);
  long long sum = 0;

  int k = omp_get_max_threads();

  long long partial_sums[k];
  int chunk_size = n / k;

#pragma omp parallel
  {
    int tid = omp_get_thread_num();
    int start = tid*chunk_size;
    int end = (tid+1)*chunk_size;
    if (tid == k-1) {
      end = n;
    }

    long long local_sum = 0;
    for (int i = start; i < end; i++) {
      local_sum += i;
    }
    partial_sums[tid] = local_sum;
  }

  for (int i = 0; i < k; i++) {
    sum += partial_sums[i];
  }

  printf("%lld\n", sum);
}
