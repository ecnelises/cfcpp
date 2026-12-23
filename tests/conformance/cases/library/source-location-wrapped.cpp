/* cf-test
purpose = "Propagate the call site through a nested constexpr expression."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto id(L l) { return l; }
constexpr auto get(L l = id(L::current())) { return l.line(); }
int main() {
  constexpr auto a = get();
  constexpr auto b = get();
  static_assert(b - a == 1);
  return 42;
}
