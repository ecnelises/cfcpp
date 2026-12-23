/* cf-test
purpose = "Report a consistent column across repeated presumed lines."
clauses = ["support.srcloc.obs","cpp.line"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#line 401
constexpr auto a = L::current();
#line 401
constexpr auto b = L::current();
int main() { return a.line() == b.line() && a.column() == b.column() ? 42 : 1; }
