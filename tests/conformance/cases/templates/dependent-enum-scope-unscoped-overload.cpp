/* cf-test
purpose = "Prefer the viable operator to the promoted integer alternative."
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
int run() {
  F f = F::x | F::y;
  return int(f);
}
} // namespace A
int main() { return A::run(); }
