/* cf-test
purpose = "Form a const class prvalue from mixed value categories."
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
  using T = decltype(flag ? static_cast<S &&>(s) : c);
  static_assert(std::is_same_v<T, const S>);
  return 42;
}
int main() { return f(false); }
