/* cf-test
purpose = "A unary right fold in a constructor template uses outer types."
clauses = ["expr.prim.fold", "temp.param"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<
      class U = T,
      std::enable_if_t<(std::is_default_constructible_v<R> && ...), int> = 0>
  X() {}
};
int main() {
  X<int, long> x;
  return 42;
}
