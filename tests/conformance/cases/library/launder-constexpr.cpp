/* cf-test
purpose = "Use a pointer to a live object in a constant expression."
clauses = ["ptr.launder", "expr.const"]
mode = "constexpr"
*/
#include <new>
constexpr int value = 42;
static_assert(std::launder(&value) == &value);
static_assert(*std::launder(&value) == 42);
