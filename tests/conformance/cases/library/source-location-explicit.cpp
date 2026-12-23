/* cf-test
purpose = "Keep the original location for an explicitly passed object."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto f(L l = L::current()) { return l; }
int main() {
  constexpr auto a = L::current();
  constexpr auto b = f(a);
  return a.line() == b.line() && a.column() == b.column() ? 42 : 1;
}
