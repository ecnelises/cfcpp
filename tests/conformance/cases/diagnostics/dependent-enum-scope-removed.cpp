/* cf-test
purpose = "Discard a bitwise operator for an enumeration with no required member."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.type.binary"
*/
#include <type_traits>
namespace A {
enum class F : unsigned { x = 40, y = 2, both = 42, mark = y };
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
int run() { return int(U::x | U::x); } // cf-fail
} // namespace A
int main() { return A::run(); }
