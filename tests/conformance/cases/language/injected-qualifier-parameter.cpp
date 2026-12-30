/* cf-test
purpose = "Declare a parameter of a nested type through an injected name."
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
int f(B::B::I n) { return n; }
int main() { return f(42); }
