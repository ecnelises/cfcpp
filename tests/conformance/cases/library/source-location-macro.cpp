/* cf-test
purpose = "Report the expansion line of a macro containing current()."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#define HERE() std::source_location::current()
constexpr auto a = HERE();
constexpr unsigned n = __LINE__ - 1;
int main() { return a.line() == n ? 42 : 1; }
