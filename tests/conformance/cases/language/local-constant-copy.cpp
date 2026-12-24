/* cf-test
purpose = "Materializing a constant initializer does not invoke a copy constructor"
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <array>
struct X {
  int n;
  constexpr X(int i) : n(i) {}
  constexpr X(const X &x) : n(x.n + 1) {}
};
constexpr X f() {
  if consteval {
    return 42;
  } else {
    return 0;
  }
}
int main() {
  constexpr auto x = f();
  return x.n;
}
