/* cf-test
purpose = "Prevent an implicit object address from escaping into a local constant."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  int i;
  void f() { constexpr auto p = this; } // cf-fail
};
int main() { return 42; }
