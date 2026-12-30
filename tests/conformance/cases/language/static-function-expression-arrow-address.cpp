/* cf-test
purpose = "Deduce a pointer from the address of a member accessed through this."
clauses = ["temp.deduct.call", "expr.unary.op"]
mode = "run"
result = 42
*/
template<class F> int call(F &&fn) { return fn(41); }
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() { return call(&this->f); }
};
int main() { return A{}.run(); }
