/* cf-test
purpose = "Only invoke quick-exit callbacks, in reverse order, without destroying objects."
clauses = ["support.start.term"]
mode = "run"
hosted = true
result = 42
stdout = "second\nfirst\n"
*/
#include <cstdio>
#include <cstdlib>

void report(const char *text) {
  std::puts(text);
  std::fflush(stdout);
}
struct Marker {
  ~Marker() { report("destructor"); }
};
Marker global;
void normal() { report("normal"); }
void first() { report("first"); }
void second() { report("second"); }
int main() {
  Marker local;
  thread_local Marker per_thread;
  if (std::at_quick_exit(first) || std::atexit(normal) ||
      std::at_quick_exit(second))
    return 1;
  std::quick_exit(42);
}
