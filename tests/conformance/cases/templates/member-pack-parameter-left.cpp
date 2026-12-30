/* cf-test
purpose = "A unary left fold can enable the preferred overload."
clauses = ["expr.prim.fold", "temp.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T,
           std::enable_if_t<(... && std::is_integral_v<R>), int> = 0>
  int f(int) {
    return 42;
  }
  int f(...) { return 2; }
};
int main() {
  X<int, char, long> x;
  return x.f(0);
}
