/* cf-test
purpose = "Use an enumerator directly in the operator's default template argument."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
#include <type_traits>
namespace A {
enum class F : unsigned { x = 40, y = 2, both = 42, mark = y };
enum class U { x = 42 };
namespace D {
template<class T, class = decltype(T::mark)> constexpr T operator|(T a, T b) {
  return T(unsigned(a) | unsigned(b));
}
} // namespace D
using D::operator|;
} // namespace A
int main() {
  using F = A::F;
  return int(F::x | F::y);
}
