/* cf-test
purpose = "Preserve a reference result when both operands bind directly."
clauses = ["expr.cond", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
struct S {
  int i;
  operator int() const { return 0; }
};
int f(bool flag) {
  S s{42};
  const S c{42};
  using T = decltype(flag ? s : c);
  static_assert(std::is_same_v<T, const S &>);
  return 42;
}
int main() { return f(false); }
