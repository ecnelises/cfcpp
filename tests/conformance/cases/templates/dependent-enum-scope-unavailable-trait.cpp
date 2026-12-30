/* cf-test
purpose = "Leave the trait false for a scoped enumeration with no marker."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
#include <type_traits>
namespace A {
enum class F : unsigned { x = 40, y = 2, both = 42, mark = y };
enum class U { x = 42 };
template<class T, class = void> struct ok : std::false_type {};
template<class T>
struct ok<T, std::void_t<decltype(T::mark)>> : std::true_type {};
template<class T, class = std::enable_if_t<ok<T>::value>>
constexpr T combine(T a, T b) {
  return T(unsigned(a) | unsigned(b));
}
namespace D {
template<class T, class = std::enable_if_t<ok<T>::value>>
constexpr T operator|(T a, T b) {
  return T(unsigned(a) | unsigned(b));
}
} // namespace D
using ::A::D::operator|;
int run() { return ok<F>::value && !ok<U>::value ? 42 : 0; }
} // namespace A
int main() { return A::run(); }
