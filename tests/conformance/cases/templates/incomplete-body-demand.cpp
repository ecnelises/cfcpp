/* cf-test
purpose = "Use an earlier runtime request in a later static assertion."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
struct X;
template<class T> struct A {
  static constexpr int f() { return "X"[0] - 46; }
};
int f() { return A<X>::f(); }
static_assert(A<X>::f() == 42);
int main() { return f(); }
