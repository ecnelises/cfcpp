/* cf-test
purpose = "Bind a temporary location in a reference parameter default."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr L get(const L &l = L::current()) { return l; }
int main() {
  constexpr auto a = get();
  constexpr auto b = get();
  static_assert(a.line() + 1 == b.line());
  return 42;
}
