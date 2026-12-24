/* cf-test
purpose = "A qualified base call suppresses virtual dispatch on the captured receiver."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "class.virtual"]
mode = "run"
result = 42
*/
struct B {
  virtual int f() { return 20; }
};
struct D : B {
  int f() override { return 22; }
  int run() {
    return [&] { return B::f() + f(); }();
  }
};
int main() {
  D d;
  return d.run();
}
