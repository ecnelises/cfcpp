/* cf-test
purpose = "Retain a tuple size of zero for a const empty array."
clauses = ["array.zero", "array.tuple"]
mode = "run"
result = 42
*/
#include <array>
#include <tuple>
constexpr std::array<int, 0> a{{}};
static_assert(std::tuple_size<decltype(a)>::value == 0);
int main() { return 42; }
