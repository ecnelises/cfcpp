/* cf-test
purpose = "The model argument supplies const and reference category without stripping volatile from the value"
clauses = ["forward"]
mode = "constexpr"
years = [23,26]
reference_requires = {"__cpp_lib_forward_like" = 202207}
*/
#include <utility>
extern volatile int n;
static_assert(std::is_same_v<decltype(std::forward_like<const int &>(n)),
                             const volatile int &>);
static_assert(
    std::is_same_v<decltype(std::forward_like<int>(n)), volatile int &&>);
static_assert(
    std::is_same_v<decltype(std::forward_like<volatile int>(1)), int &&>);
static_assert(noexcept(std::forward_like<int>(1)));
