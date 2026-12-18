#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <assert.h>
#include <time.h>

double seconds() {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec + (double)t.tv_nsec/1e9;
}

// n: input size
// in: pointer to input
// out: pointer to output
// returns: size of output
size_t filter(size_t n,
              int *in,
              int *out) {
  size_t p = 0;
  for (size_t i = 0; i < n; i++) {
    if (in[i] >= 0) {
      out[p] = in[i];
      p++;
    }
  }
  return p;
}

size_t filter_openmp(size_t n,
                     int *in,
                     int *out) {
  int k = omp_get_max_threads();
  size_t chunk_size = n / k;

  int* local_outputs[k];
  size_t local_sizes[k];

#pragma omp parallel
  {
    int tid = omp_get_thread_num();
    int start = tid * chunk_size;
    int end = (tid+1) * chunk_size;
    if (tid == k-1) {
      end = n;
    }

    int* local_output =
      malloc((end-start) * sizeof(int));
    local_sizes[tid] =
      filter(end-start,
             &in[start],
             local_output);
    local_outputs[tid] = local_output;
  }

  size_t p = 0;
  for (int tid = 0; tid < k; tid++) {
    int* local_output = local_outputs[tid];
    for (size_t i = 0; i < local_sizes[tid]; i++) {
      out[p] = local_output[i];
      p++;
    }
  }
  return p;
}

size_t filter_openmp_better(size_t n,
                            int *in,
                            int *out) {
  int k = omp_get_max_threads();
  size_t chunk_size = n / k;

  int* local_outputs[k];
  size_t local_sizes[k];

#pragma omp parallel
  {
    int tid = omp_get_thread_num();
    int start = tid * chunk_size;
    int end = (tid+1) * chunk_size;
    if (tid == k-1) {
      end = n;
    }

    int* local_output =
      malloc((end-start) * sizeof(int));
    local_sizes[tid] =
      filter(end-start,
             &in[start],
             local_output);
    local_outputs[tid] = local_output;
  }

  size_t offsets[k];
  size_t output_size = local_sizes[0];
  offsets[0] = 0;
  for (int tid = 1; tid < k; tid++) {
    output_size += local_sizes[tid];
    offsets[tid] =
      offsets[tid-1] + local_sizes[tid-1];
  }

#pragma omp parallel
  {
    int tid = omp_get_thread_num();
    int* local_output = local_outputs[tid];
    int local_size = local_sizes[tid];
    size_t offset = offsets[tid];

    for (int i = 0; i < local_size; i++) {
      out[offset+i] = local_output[i];
    }
    free(local_output);
  }

  return output_size;
}

int main(int argc, char* argv[]) {
  assert(argc == 2);
  int n = atoi(argv[1]);

  int* input = calloc(n, sizeof(int));
  int* expected = calloc(n, sizeof(int));
  int* output = calloc(n, sizeof(int));

  for (int i = 0; i < n; i++) {
    input[i] = i % 10 - 5;
  }

  double bef, aft;

  bef = seconds();
  int expected_m =
    filter(n, input, expected);
  aft = seconds();
  printf("Sequential: %fs\n", aft-bef);

  bef = seconds();
  int openmp_m =
    filter_openmp(n, input, output);
  aft = seconds();
  printf("OpenMP: %fs\n", aft-bef);

  assert(expected_m == openmp_m);
  for (int i = 0; i < expected_m; i++) {
    if (expected[i] != output[i]) {
      printf("Mismatch at %d, %d != %d\n",
             i, expected[i], output[i]);
      exit(1);
    }
  }

  bef = seconds();
  openmp_m =
    filter_openmp_better(n, input, output);
  aft = seconds();
  printf("OpenMP better: %fs\n", aft-bef);

  assert(expected_m == openmp_m);
  for (int i = 0; i < expected_m; i++) {
    if (expected[i] != output[i]) {
      printf("Mismatch at %d, %d != %d\n",
             i, expected[i], output[i]);
      exit(1);
    }
  }
}
