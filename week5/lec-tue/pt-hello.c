#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void* thread_function(void*) {
  printf("hello from thread!\n");
}

int main() {
  printf("hello\n");
  pthread_t t;
  pthread_create(&t,
                 NULL,
                 &thread_function,
                 NULL);
  void* ret;
  pthread_join(t, &ret);
  printf("created thread\n");
  exit(0);
}
