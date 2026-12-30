/* cf-test
purpose = "Declare a data member with a repeated qualifier on its type."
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
struct A {
  B::B::I x = 42;
};
int main() { return A{}.x; }
