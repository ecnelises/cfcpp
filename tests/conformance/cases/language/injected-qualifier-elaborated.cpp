/* cf-test
purpose = "Declare an object with a qualified elaborated type specifier."
clauses = ["class.qual", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
int main() {
  struct B::B b;
  return b.val;
}
