/* cf-test
purpose = "A constant reference may not refer to an unknown external binding."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  int i;
};
void f(X &x) { constexpr X &ref = x; } // cf-fail
int main() { return 42; }
