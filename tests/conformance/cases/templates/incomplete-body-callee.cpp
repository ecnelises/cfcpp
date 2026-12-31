/* cf-test
purpose = "Add the delayed member and its nested callees to the constant evaluator."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return h(); }
  static constexpr int h() { return "X"[0] - 46; }
};
int test() {
  constexpr int v = A<X>::f();
  static_assert(v == 42);
  return v;
}
struct X {
  int i;
};
int main() { return test(); }
