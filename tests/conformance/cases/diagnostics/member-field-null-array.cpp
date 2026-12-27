/* cf-test
purpose = "Applying a value-initialized member pointer from the tail of an array is not a constant expression."
clauses = ["dcl.init.aggr", "expr.mptr.oper", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct S { int x; };
using P = int S::*;
constexpr S s{42};
constexpr P fields[2] = {&S::x};
constexpr int n = s.*fields[1]; // cf-fail
