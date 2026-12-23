/* cf-test
purpose = "Observe a file name and an empty function name at namespace scope."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr auto l = L::current();
static_assert(l.line() == __LINE__ - 1);
static_assert(l.function_name()[0] == '\0');
int main() { return l.file_name()[0] ? 42 : 1; }
