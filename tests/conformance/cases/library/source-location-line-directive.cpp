/* cf-test
purpose = "Use the file and line specified in a line directive."
clauses = ["support.srcloc.cons","cpp.line"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
#line 412 "foo.cc"
constexpr auto a = L::current();
static_assert(a.line() == 412);
int main() { return a.file_name()[0] == 'f' ? 42 : 1; }
