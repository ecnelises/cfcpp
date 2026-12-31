/* cf-test
purpose = "Keep a valid body in an unchosen operand available for instantiation."
clauses = ["temp.inst", "expr.cond"]
mode = "run"
result = 42
*/
struct X;
template<class T> struct A {
  static constexpr int f() { return 42; }
};
int f() {
  constexpr int n = true ? 42 : A<X>::f();
  return n;
}
int main() { return f(); }
