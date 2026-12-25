/* cf-test
purpose = "Expand a deduced pack in a default non-type template argument."
clauses = ["temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class... Ts, bool ok = std::is_constructible_v<int,Ts...>>
constexpr int f(Ts... args) { return ok ? 42 : -1; }
constexpr int f(...) { return -1; }
static_assert(f(1) == 42);
static_assert(f(1,2) == -1);
int main() { return f(0); }
