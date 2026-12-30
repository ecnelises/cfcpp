/* cf-test
purpose = "Infer a pointer to the unqualified static member."
clauses = ["dcl.spec.auto", "conv.func"]
mode = "run"
result = 42
*/
struct B {};
struct A : B {
  static int f(int n) { return n + 1; }
  int run() {
    auto cb = f;
    return cb(41);
  }
};
int main() { return A{}.run(); }
