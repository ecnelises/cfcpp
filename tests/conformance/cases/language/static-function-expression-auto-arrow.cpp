/* cf-test
purpose = "Infer a pointer taken through this."
clauses = ["dcl.spec.auto", "expr.unary.op"]
mode = "run"
result = 42
*/
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() {
    auto cb = &this->f;
    return cb(41);
  }
};
int main() { return A{}.run(); }
