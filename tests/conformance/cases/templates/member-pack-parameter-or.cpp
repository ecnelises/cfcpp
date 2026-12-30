/* cf-test
purpose = "An integral type later in the enclosing pack can satisfy a disjunction."
clauses = ["expr.prim.fold", "temp.variadic"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T,
           std::enable_if_t<(false || ... || std::is_integral_v<R>), int> = 0>
  int f(int) {
    return 42;
  }
  int f(...) { return 2; }
};
int main() {
  X<int, double, char> x;
  return x.f(0);
}
