#include <stdio.h>
#include <unistd.h>

int main() {
  pid_t x = fork();
  if (x == 0) {
    execv("./prints",
          NULL);
  } else {
    printf("I must be the parent\n");
  }
}
