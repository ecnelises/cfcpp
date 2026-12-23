/* cf-test
purpose = "Obtain non-null strings after default initialization."
clauses = ["support.srcloc.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <source_location>
using L = std::source_location;
constexpr L l;
static_assert(l.file_name() != nullptr);
static_assert(l.function_name() != nullptr);
static_assert(noexcept(L{}));
int main() { return 42; }
