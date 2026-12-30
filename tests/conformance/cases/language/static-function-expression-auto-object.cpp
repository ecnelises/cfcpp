/* cf-test
purpose = "Infer a pointer through explicit object member access."
clauses = ["dcl.spec.auto", "expr.ref"]
mode = "run"
result = 42
*/
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() {
    auto cb = (*this).f;
    return cb(41);
  }
};
int main() { return A{}.run(); }
