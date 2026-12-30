/* cf-test
purpose = "Form the substitution for an empty pack."
clauses = ["temp.deduct", "temp.variadic"]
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
  X<long> x;
  return x.f(0);
}
