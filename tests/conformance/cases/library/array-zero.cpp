/* cf-test
purpose = "For an array of length zero begin and end compare equal."
clauses = ["array.zero"]
mode = "constexpr"
*/
#include <array>
constexpr std::array<int, 0> empty{};
static_assert(empty.empty() && empty.begin() == empty.end());
