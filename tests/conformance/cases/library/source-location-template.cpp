/* cf-test
purpose = "Rebind a function template default argument at each specialization call."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
template <class T> constexpr auto f(T x, L l = L::current()) {
  return l.line() + x;
}
int main() {
  constexpr auto a = f(1);
  constexpr auto b = f(1);
  static_assert(a + 1 == b);
  return 42;
}
