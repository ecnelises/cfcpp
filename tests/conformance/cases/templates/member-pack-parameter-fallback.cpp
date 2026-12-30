/* cf-test
purpose = "An element failing the condition leaves the ellipsis overload."
clauses = ["temp.deduct", "temp.deduct.call"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T,
           std::enable_if_t<
               std::conjunction_v<std::is_integral<U>, std::is_integral<R>...>,
               int> = 0>
  int f(int) {
    return 42;
  }
  int f(...) { return 2; }
};
int main() {
  X<long, int, double> x;
  return 44 - x.f(0);
}
