/* cf-test
purpose = "Distinguish function and namespace scope using the same default argument."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto f(L l = L::current()) { return l; }
constexpr auto outside = f();
int main() {
  auto inside = f();
  return outside.function_name()[0] == 0 && inside.function_name()[0] != 0 ? 42
                                                                           : 1;
}
