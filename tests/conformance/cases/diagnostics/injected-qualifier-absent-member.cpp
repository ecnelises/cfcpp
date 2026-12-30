/* cf-test
purpose = "Reject a missing terminal member even after a valid repeated qualifier."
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
int main() { return B::B::notfound; } // cf-fail
