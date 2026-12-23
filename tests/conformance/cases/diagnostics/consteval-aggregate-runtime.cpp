/* cf-test
purpose = "Require a constant aggregate if its default initializer uses an immediate call on a prior member."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
struct S {
  int x;
  int y = twice(x);
};
int f(int n) { return S{n}.y; } // cf-fail
