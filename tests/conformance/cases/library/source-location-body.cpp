/* cf-test
purpose = "Keep the location in a function body independent of its callers."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr L where() { return L::current(); }
int main() {
  auto a = where();
  auto b = where();
  return a.line() == b.line() ? 42 : 1;
}
