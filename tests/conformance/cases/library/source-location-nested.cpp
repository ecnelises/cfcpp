/* cf-test
purpose = "Retain a location through nested default arguments."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto f(L l = L::current()) { return l.line(); }
constexpr auto g(unsigned n = f()) { return n; }
int main() {
  constexpr auto a = g();
  constexpr auto b = g();
  return a + 1 == b ? 42 : 1;
}
