/* cf-test
purpose = "The lambda retains the enclosing class's access to an inherited protected method."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "class.protected"]
mode = "run"
result = 42
*/
struct B {
protected:
  int f() const { return 42; }
};
struct D : B {
  int run() const {
    return [=] { return f(); }();
  }
};
int main() {
  D d;
  return d.run();
}
