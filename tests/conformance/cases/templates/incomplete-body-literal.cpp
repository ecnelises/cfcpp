/* cf-test
purpose = "Require only a constant return value from the incomplete specialization."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return 42; }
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
