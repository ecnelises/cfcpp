/* cf-test
purpose = "Deduce the parameter from a complete member template-id."
clauses = ["temp.deduct.call", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct Callback {
  int n;
  template<class F> Callback(F &&fn) : n(fn(41)) {}
};
int g(Callback c) { return c.n; }
struct B {};
struct A : B {
  template<class T> static T f(T n) { return n + 1; }
  int run() { return g(this->f<int>); }
};
int main() { return A{}.run(); }
