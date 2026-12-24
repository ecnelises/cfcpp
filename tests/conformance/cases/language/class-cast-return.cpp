/* cf-test
purpose = "Preserve a class value across a decltype(auto) return"
clauses = ["expr.static.cast", "expr.type.conv", "dcl.init"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  int n;
};
template <class T> constexpr decltype(auto) copy(T &&x) {
  return static_cast<T>(static_cast<T &&>(x));
}
static_assert(std::is_same_v<decltype(copy(X{})), X>);
static_assert(copy(X{42}).n == 42);
int main() { return copy(X{42}).n; }
