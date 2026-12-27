/* cf-test
purpose = "Calling exit drains thread objects registered during a thread destructor before calling atexit callbacks."
clauses = ["basic.start.term", "support.start.term", "stmt.dcl"]
mode = "run"
hosted = true
result = 42
stdout = "1234"
*/
#include <cstdio>
#include <cstdlib>
void finish() { std::putchar('4'); }
struct Trace {
  char value;
  ~Trace() { std::putchar(value); }
};
struct Register {
  ~Register() {
    std::putchar('1');
    thread_local Trace nested{'2'};
    (void)nested;
  }
};
int main() {
  if (std::atexit(finish))
    return 1;
  thread_local Trace first{'3'};
  thread_local Register second;
  (void)first;
  (void)second;
  std::exit(42);
}
