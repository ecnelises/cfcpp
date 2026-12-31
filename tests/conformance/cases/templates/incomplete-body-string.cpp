/* cf-test
purpose = "Make a new string literal available during evaluation."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return "X"[0] - 46; }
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
