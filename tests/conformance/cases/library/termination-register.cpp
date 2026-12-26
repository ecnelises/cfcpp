/* cf-test
purpose = "A handler registered by a running exit handler precedes the older pending callbacks."
clauses = ["basic.start.term", "support.start.term"]
mode = "run"
hosted = true
result = 42
stdout = "outer\nadded\npending\n"
*/
#include <cstdio>
#include <cstdlib>

void added() { std::puts("added"); }
void pending() { std::puts("pending"); }
void outer() {
  std::puts("outer");
  if (std::atexit(added))
    std::_Exit(2);
}
int main() {
  if (std::atexit(pending) || std::atexit(outer))
    return 1;
  return 42;
}
