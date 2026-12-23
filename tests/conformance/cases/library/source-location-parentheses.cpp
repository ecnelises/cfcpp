/* cf-test
purpose = "Treat a parenthesized id-expression as a direct invocation."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
int main() {
  auto a = (L::current)();
  return a.line() + 1 == __LINE__ ? 42 : 1;
}
