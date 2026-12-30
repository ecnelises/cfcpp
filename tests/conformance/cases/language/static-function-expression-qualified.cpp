/* cf-test
purpose = "Deduce from the member named with its class inside the member body."
clauses = ["temp.deduct.call", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
template<class F> int call(F &&fn) { return fn(41); }
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() { return call(A::f); }
};
int main() { return A{}.run(); }
