/* cf-test
purpose = "Locate the invocation of a closure that uses a default argument."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
int main() {
  auto f = [](L l = L::current()) { return l.line(); };
  auto a = f();
  auto b = f();
  return b - a == 1 ? 42 : 1;
}
