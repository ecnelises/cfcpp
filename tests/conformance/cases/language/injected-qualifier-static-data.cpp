/* cf-test
purpose = "Use a repeated class name before a static data member."
clauses = ["class.qual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
int main() { return B::B::val; }
