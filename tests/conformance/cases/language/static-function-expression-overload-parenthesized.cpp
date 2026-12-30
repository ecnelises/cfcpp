/* cf-test
purpose = "Preserve one object evaluation in a parenthesized overloaded call."
clauses = ["expr.ref", "over.call"]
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
  static void f();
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
  int result = (get().f)(40);
  return n == 1 ? result + 1 : 1;
}
