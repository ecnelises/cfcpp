/* cf-test
purpose = "Prefix an expansion with a defaulted parameter of the member template."
clauses = ["temp.variadic", "temp.param"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<
      class U = T,
      std::enable_if_t<std::conjunction_v<std::is_default_constructible<U>,
                                          std::is_default_constructible<R>...>,
                       int> = 0>
  X() {}
};
int main() {
  X<int, long> x;
  return 42;
}
