/* cf-test
purpose = "Form a default type argument by expanding the deduced function template parameter pack."
clauses = ["temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class... Ts, class R = std::common_type_t<Ts...>>
constexpr R add(Ts... ts) { return (ts + ...); }
static_assert(std::is_same_v<decltype(add(2, 40L)), long>);
int main() { return add(2, 40L); }
