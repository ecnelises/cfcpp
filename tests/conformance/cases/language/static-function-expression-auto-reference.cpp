/* cf-test
purpose = "Bind a deduced reference to the function itself."
clauses = ["dcl.spec.auto", "dcl.init.ref"]
mode = "run"
result = 42
*/
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() {
    auto &cb = (*this).f;
    return cb(41);
  }
};
int main() { return A{}.run(); }
