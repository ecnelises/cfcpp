/* cf-test
purpose = "Infer the address of the unqualified static member."
clauses = ["dcl.spec.auto", "expr.unary.op"]
mode = "run"
result = 42
*/
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() {
    auto cb = &f;
    return cb(41);
  }
};
int main() { return A{}.run(); }
