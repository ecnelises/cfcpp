/* cf-test
purpose = "Deduce a const class prvalue when the first class operand is const."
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
  using T = decltype(flag ? c : S{42});
  static_assert(std::is_same_v<T, const S>);
  return 42;
}
int main() { return f(false); }
