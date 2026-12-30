/* cf-test
purpose = "Preserve the enumeration result in decltype."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
#include <type_traits>
namespace A {
enum F : unsigned { x = 40, y = 2, both = 42, mark = y };
enum class U { x = 42 };
template<class T, class = void> struct ok : std::false_type {};
template<class T>
struct ok<T, std::void_t<decltype(T::mark)>> : std::true_type {};
namespace D {
template<class T, class = std::enable_if_t<ok<T>::value>>
constexpr T operator|(T a, T b) {
  return T(unsigned(a) | unsigned(b));
}
} // namespace D
using ::A::D::operator|;
int run() { return std::is_same_v<decltype(F::x | F::y), F> ? 42 : 0; }
} // namespace A
int main() { return A::run(); }
