/* cf-test
purpose = "Typed arithmetic passes its operands by reference and returns exactly the named type"
clauses = ["arithmetic.operations"]
mode = "constexpr"
*/
#include <functional>
static_assert(std::is_same_v<decltype(std::plus<short>{}(1, 2)), short>);
static_assert(
    std::is_same_v<decltype(std::negate<unsigned char>{}(1)), unsigned char>);
static_assert(std::plus<short>{}(40, 2) == 42);
