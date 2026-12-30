/* cf-test
purpose = "Deduce a forwarding reference from a member of the dereferenced current object."
clauses = ["temp.deduct.call", "expr.ref"]
mode = "run"
result = 42
*/
template<class F> int call(F &&fn) { return fn(41); }
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() { return call((*this).f); }
};
int main() { return A{}.run(); }
