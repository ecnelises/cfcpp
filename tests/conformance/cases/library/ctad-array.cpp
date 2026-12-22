/* cf-test
purpose = "The array deduction guide determines element type and extent."
clauses = ["array.cons"]
mode = "constexpr"
*/
#include <array>
constexpr std::array a{10, 12, 20};
static_assert(a.size() == 3 && a[2] == 20);
