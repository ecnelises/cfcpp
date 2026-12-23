/* cf-test
purpose = "Preserve the preprocessing line constant while rebinding current()."
clauses = ["support.srcloc.cons","cpp.predefined"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto f(L l = L::current()) { return l.line(); }
#line 40
constexpr auto g(unsigned n = __LINE__) { return n; }
int main() {
#line 86
  constexpr auto a = f();
  constexpr auto b = f();
  return g() == 40 && a == 86 && b == 87 ? 42 : 1;
}
