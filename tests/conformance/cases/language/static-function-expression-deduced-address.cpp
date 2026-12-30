/* cf-test
purpose = "Evaluate the object when a deduced pointer takes an explicit address."
clauses = ["expr.ref", "expr.unary.op"]
mode = "run"
result = 42
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
template<class F> int call(F &&fn) { return fn(41); }
int n;
struct A {
  static int f(int x) { return x + 1; }
};
A a;
A &get() {
  ++n;
  return a;
}
A *ptr() {
  ++n;
  return &a;
}
int main() {
  auto p = &get().f;
  return n == 1 ? p(40) + 1 : 1;
}
