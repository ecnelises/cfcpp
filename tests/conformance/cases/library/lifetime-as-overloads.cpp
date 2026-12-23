/* cf-test
purpose = "Check noexcept and the return type of all eight cv overloads."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
using U = unsigned;
template <class V, class T>
constexpr bool ok =
    std::is_same_v<decltype(std::start_lifetime_as<U>(std::declval<V *>())),
                   T *> &&
    std::is_same_v<decltype(std::start_lifetime_as_array<U>(std::declval<V *>(),
                                                            1)),
                   T *> &&
    noexcept(std::start_lifetime_as<U>(std::declval<V *>())) &&
    noexcept(std::start_lifetime_as_array<U>(std::declval<V *>(), 1));
static_assert(ok<void, U>);
static_assert(ok<const void, const U>);
static_assert(ok<volatile void, volatile U>);
static_assert(ok<const volatile void, const volatile U>);
int main() { return 42; }
