/* cf-test
purpose = "A named member function template has the same enclosing bindings as a constructor template."
clauses = ["temp.variadic", "temp.mem"]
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
  return x.f();
}
