/* cf-test
purpose = "Require a complete type when an evaluated free template takes its size."
clauses = ["temp.inst", "expr.sizeof"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X;
template<class T> constexpr int f(int n) { return sizeof(T) + 38; } // cf-fail
int test() {
  constexpr int v = f<X>(2);
  static_assert(v == 42);
  return v;
}
struct X {
  int v;
};
int main() { return test(); }
