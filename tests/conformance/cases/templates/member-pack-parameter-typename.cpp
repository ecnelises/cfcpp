/* cf-test
purpose = "A nested dependent type after an expansion determines the constant parameter type."
clauses = ["temp.variadic", "temp.res"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T,
           typename std::enable_if<
               std::conjunction_v<std::is_default_constructible<U>,
                                  std::is_default_constructible<R>...>,
               int>::type = 0>
  X() {}
};
int main() {
  X<int, long> x;
  return 42;
}
