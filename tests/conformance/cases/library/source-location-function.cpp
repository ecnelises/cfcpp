/* cf-test
purpose = "Record the enclosing function on a constexpr default argument."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto where(L x = L::current()) { return x; }
int main() {
  constexpr auto a = where();
  return a.function_name()[0] ? 42 : 1;
}
