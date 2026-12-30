/* cf-test
purpose = "Preserve the aggregate and default construction traits when the element default constructor is deleted."
clauses = ["array.zero", "array.overview"]
mode = "run"
result = 42
*/
#include <array>
#include <type_traits>
struct X {
  X() = delete;
};
using A = std::array<X, 0>;
static_assert(std::is_aggregate_v<A> && std::is_default_constructible_v<A>);
constexpr A a{};
int main() { return a.begin() == a.end() ? 42 : 1; }
