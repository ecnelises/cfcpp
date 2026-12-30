/* cf-test
purpose = "Call a static member after a repeated qualifier."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
int main() { return B::B::f(); }
