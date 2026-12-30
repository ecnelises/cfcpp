/* cf-test
purpose = "Name a nested alias through the class's own injected name."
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
int main() { return B::B::I(42); }
