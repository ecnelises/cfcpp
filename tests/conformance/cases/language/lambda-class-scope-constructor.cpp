/* cf-test
purpose = "Invoke a closure passed to a templated constructor."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct V {
  int n;
  template<class F> V(F f) : n(f()) {}
};
struct X {
  int n = 42;
  V v{[&] { return n; }};
};
int main() {
  X x;
  return x.v.n;
}
