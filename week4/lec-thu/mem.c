#include <stdio.h>
#include <stdlib.h>

int main() {
  char* p = malloc(1024*1024*1024*40L);
  for (size_t i = 0;
       i < 1024*1024*1024*40L;
       i++) {
    p[i] = 1;
  }
  for (;;);
}
