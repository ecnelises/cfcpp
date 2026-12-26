/* cf-test
purpose = "Call exit indirectly and leave active automatic objects undestroyed."
clauses = ["basic.start.term", "support.start.term"]
mode = "run"
hosted = true
result = 42
stdout = "thread\nsecond\nfirst\nstatic\n"
*/
#include <cstdio>
#include <cstdlib>

struct Marker {
  const char *text;
  ~Marker() { std::puts(text); }
};
Marker global{"static"};
void first() { std::puts("first"); }
void second() { std::puts("second"); }
void stop(void (*finish)(int)) {
  Marker local{"automatic"};
  thread_local Marker per_thread{"thread"};
  finish(42);
}
int main() {
  int (*add)(void (*)()) = std::atexit;
  if (add(first) || add(second))
    return 1;
  stop(std::exit);
  return 2;
}
