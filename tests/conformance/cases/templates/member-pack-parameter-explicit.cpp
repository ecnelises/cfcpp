/* cf-test
purpose = "An explicit empty argument list can select the dependent member template."
clauses = ["temp.variadic", "temp.deduct.call"]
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
  int f() {
    return 42;
  }
};
int main() {
  X<int, long> x;
  return x.template f<>();
}
