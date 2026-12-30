/* cf-test
purpose = "Resolve the actual class name after a type alias."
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
using A = B;
int main() { return A::B::val; }
