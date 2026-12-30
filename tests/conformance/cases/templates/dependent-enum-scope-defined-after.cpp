/* cf-test
purpose = "Define the enumeration after the operator and the using-declaration."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
#include <type_traits>
namespace A {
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
enum class F : unsigned { x = 40, y = 2, both = 42, mark = y };
enum class U { x = 42 };
int run() { return int(F::x | F::y); }
} // namespace A
int main() { return A::run(); }
