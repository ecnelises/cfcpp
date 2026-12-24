/* cf-test
purpose = "A static inherited function requires no enclosing object for a capture default."
clauses = ["expr.prim.lambda.capture", "class.member.lookup"]
mode = "run"
result = 42
*/
struct B {
  static int f() { return 42; }
};
struct D : B {
  static int run() {
    return [&] { return f(); }();
  }
};
int main() { return D::run(); }
