/* cf-test
purpose = "A grouped sizeof comparison is one fold operand."
clauses = ["expr.prim.fold", "temp.variadic"]
mode = "run"
result = 42
*/
#include <type_traits>
template<class T, class... R> struct X {
  template<class U = T, std::enable_if_t<((sizeof(R) > 0) && ...), int> = 0>
  int f(int) {
    return 42;
  }
  int f(...) { return 2; }
};
int main() {
  X<int, char, long> x;
  return x.f(0);
}
