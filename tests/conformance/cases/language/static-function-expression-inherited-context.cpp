/* cf-test
purpose = "Deduce a forwarding reference from an unqualified static member in a derived class."
clauses = ["temp.deduct.call", "class.static.mfct"]
mode = "run"
result = 42
*/
template<class F> int call(F &&fn) { return fn(41); }
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() { return call(f); }
};
int main() { return A{}.run(); }
