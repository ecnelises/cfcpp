/* cf-test
purpose = "A type expanded entirely from the enclosing class pack can determine a member parameter."
clauses = ["temp.variadic", "temp.param"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<
      class U = T,
      std::enable_if_t<std::conjunction_v<std::is_default_constructible<R>...>,
                       int> = 0>
  int f() {
    return 42;
  }
};
int main() {
  X<int, long> x;
  return x.f();
}
