/* cf-test
purpose = "Null member pointer application is not a core constant expression."
clauses = ["expr.mptr.oper","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X { int n; };
constexpr X x{42};
constexpr int X::*p = nullptr;
constexpr int n = x.*p; // cf-fail
