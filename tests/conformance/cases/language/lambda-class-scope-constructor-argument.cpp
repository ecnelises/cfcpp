/* cf-test
purpose = "Call the captured closure with a parameter in a constructor."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct V {
  int n;
  template<class F> V(F f) : n(f(2)) {}
};
struct X {
  int n = 40;
  V v{[&](int i) { return n + i; }};
};
int main() { return X{}.v.n; }
