/* cf-test
purpose = "Evaluate the object in an implicitly converted wrapper argument."
clauses = ["expr.ref", "class.conv.ctor"]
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
  int result = g(get().f);
  return n == 1 ? result - 1 + 1 : 1;
}
