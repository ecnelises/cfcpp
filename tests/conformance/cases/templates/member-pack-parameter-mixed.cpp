/* cf-test
purpose = "A binary fold uses the defaulted member argument as its initializer."
clauses = ["expr.prim.fold", "temp.variadic"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T,
           std::enable_if_t<(std::is_default_constructible_v<U> && ... &&
                             std::is_default_constructible_v<R>),
                            int> = 0>
  X() {}
};
int main() {
  X<int, long> x;
  return 42;
}
