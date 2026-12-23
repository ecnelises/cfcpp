/* cf-test
purpose = "Compare an ordinary call to the presumed source line."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
int main() {
  auto l = L::current();
  return l.line() == __LINE__ - 1 ? 42 : 1;
}
