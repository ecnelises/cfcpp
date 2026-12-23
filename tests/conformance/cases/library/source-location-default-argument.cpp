/* cf-test
purpose = "Identify distinct use sites for one default argument."
clauses = ["support.srcloc.cons","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto line(L x = L::current()) { return x.line(); }
int main() {
  constexpr unsigned a = line();
  constexpr unsigned b = line();
  static_assert(a + 1 == b);
  return b - a + 41;
}
