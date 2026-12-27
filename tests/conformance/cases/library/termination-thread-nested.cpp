/* cf-test
purpose = "Drain thread-local objects initialized by a destructor before resuming the older registrations."
clauses = ["basic.start.term", "stmt.dcl", "basic.stc.thread"]
mode = "run"
result = 42
stdout = "1234"
hosted = true
*/
#include <cstdio>

struct Trace {
  char value;
  explicit Trace(char c) : value(c) {}
  ~Trace() { std::putchar(value); }
};

struct Last {
  ~Last() {
    std::putchar('1');
    thread_local Trace third('3');
    thread_local Trace second('2');
    (void)third;
    (void)second;
  }
};

int main() {
  thread_local Trace earlier('4');
  thread_local Last last;
  (void)earlier;
  (void)last;
  return 42;
}
