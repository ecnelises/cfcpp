// A transfer must release every abandoned frame and its stack objects.
#include <csetjmp>

std::jmp_buf start;
int visits;

void step(int depth) {
  volatile unsigned char scratch[4096];
  scratch[depth] = 1;
  if (depth)
    step(depth - 1);
  std::longjmp(start, scratch[depth]);
}

int main() {
  setjmp(start);
  if (++visits < 256) {
    volatile int local[1024];
    local[0] = 7;
    step(local[0]);
  }
  return 42;
}
