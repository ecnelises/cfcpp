/* cf-test
purpose = "A failed dependent type default discards only the substituting overload."
clauses = ["temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class... Ts, class = std::enable_if_t<std::is_constructible_v<int,Ts...>>>
constexpr int f(Ts... args) { return 42; }
constexpr int f(...) { return -1; }
static_assert(f(1) == 42);
static_assert(f(1,2) == -1);
int main() { return f(0); }
