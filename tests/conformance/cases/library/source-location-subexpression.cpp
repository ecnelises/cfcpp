/* cf-test
purpose = "Rebind a source location used as a subexpression inside a default argument."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr unsigned f(unsigned x = L::current().line()) { return x; }
int main() {
  auto a = f();
  auto b = f();
  return b == a + 1 ? 42 : 1;
}
