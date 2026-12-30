/* cf-test
purpose = "A repeated class name in ordinary terminal lookup names a constructor."
clauses = ["class.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  enum Choice { no, yes };
  static constexpr int val = 42;
  using I = int;
  static int f() { return 42; }
};
int main() {
  B::B b; // cf-fail
  return b.val;
}
