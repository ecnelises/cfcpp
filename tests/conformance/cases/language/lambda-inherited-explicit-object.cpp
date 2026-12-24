/* cf-test
purpose = "Deduce the captured derived object for an inherited explicit object parameter."
clauses = ["expr.prim.lambda.capture", "class.member.lookup", "dcl.fct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct B {
  template <typename Self> int f(this Self &&s) { return s.x; }
};
struct D : B {
  int x = 42;
  int run() {
    return [this] { return f(); }();
  }
};
int main() {
  D d;
  return d.run();
}
