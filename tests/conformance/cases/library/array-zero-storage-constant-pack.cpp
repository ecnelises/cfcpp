/* cf-test
purpose = "Expand a constant template argument pack inside nested aggregate braces."
clauses = ["array.overview", "temp.variadic"]
mode = "run"
result = 42
*/
#include <array>
template<int... I> constexpr auto make() {
  return std::array<int, sizeof...(I)>{{I...}};
}
constexpr auto a = make<>();
constexpr auto b = make<3, 39>();
static_assert(a.empty());
int main() { return b[0] + b[1]; }
