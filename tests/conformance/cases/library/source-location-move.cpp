/* cf-test
purpose = "Preserve line and column through copy construction and assignment from an xvalue."
clauses = ["support.srcloc.class"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#include <utility>
int main() {
  constexpr auto a = L::current();
  auto b = a;
  L c;
  c = std::move(b);
  return a.line() == c.line() && a.column() == c.column() ? 42 : 1;
}
