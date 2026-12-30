/* cf-test
purpose = "A failed substitution with no fallback leaves no viable member function."
clauses = ["temp.deduct", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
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
};
int main() {
  X<int, double> x;
  return x.f(0); // cf-fail
}
