/* cf-test
purpose = "Keep declaration-site name lookup when rebinding a default."
clauses = ["support.srcloc.cons","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr int n = 40;
constexpr int f(int x = n + L::current().line()) { return x; }
int main() {
  int n = 50;
#line 2
  return f();
}
