/* cf-test
purpose = "Expand the same fold when deducing a member function call."
clauses = ["expr.prim.fold", "temp.deduct.call"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<
      class U = T,
      std::enable_if_t<(std::is_default_constructible_v<R> && ...), int> = 0>
  int f() {
    return 42;
  }
};
int main() {
  X<int, long> x;
  return x.f();
}
