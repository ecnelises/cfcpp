/* cf-test
purpose = "Class template argument deduction selects the default void specialization"
clauses = ["arithmetic.operations"]
mode = "constexpr"
*/
#include <functional>
constexpr std::plus add;
static_assert(add(40L, 2) == 42);
static_assert(std::is_same_v<decltype(add), const std::plus<void>>);
