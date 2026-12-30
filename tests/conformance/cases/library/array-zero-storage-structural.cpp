/* cf-test
purpose = "Use two empty arrays as equivalent constant template arguments."
clauses = ["array.zero", "temp.arg.nontype"]
mode = "run"
result = 42
*/
#include <array>
#include <type_traits>
template<std::array<int, 0> A> struct T {};
constexpr std::array<int, 0> x{}, y{};
static_assert(std::is_same_v<T<x>, T<y>>);
int main() { return 42; }
