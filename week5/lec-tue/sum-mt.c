#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <pthread.h>

struct task {
  int start;
  int end;
  long long *sum;
  pthread_mutex_t *sum_lock;
};

void* thread(void* p) {
  struct task *p2 = (struct task*)p;
  struct task t = *p2;
  long long local_sum = 0;
  for (int i = t.start;
       i < t.end;
       i++) {
    local_sum += i;
  }
  pthread_mutex_lock(t.sum_lock);
  *t.sum += local_sum;
  pthread_mutex_unlock(t.sum_lock);
  return NULL;
}

int main(int argc, char* argv[]) {
  assert(argc == 3);
  int n = atoi(argv[1]);
  int k = atoi(argv[2]);
  long long sum = 0;
  pthread_mutex_t sum_lock;
  pthread_mutex_init(&sum_lock, NULL);

  pthread_t tids[k];
  struct task tasks[k];

  int chunk_size = n / k;

  for (int i = 0; i < k; i++) {
    tasks[i].start = i * chunk_size;
    tasks[i].end = (i+1) * chunk_size;
    tasks[i].sum = &sum;
    tasks[i].sum_lock = &sum_lock;

    if (i == k-1) {
      tasks[i].end = n;
    }

    pthread_create(&tids[i], NULL,
                   &thread, &tasks[i]);
  }
  for (int i = 0; i < k; i++) {
    pthread_join(tids[i], NULL);
  }
  printf("%lld\n", sum);
}
