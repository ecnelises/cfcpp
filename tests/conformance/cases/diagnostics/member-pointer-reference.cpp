/* cf-test
purpose = "A pointer-to-member cannot designate a reference member."
clauses = ["dcl.mptr","expr.unary.op"]
mode = "diagnose"
code = "E.member.reference"
*/
struct A { int& x; };
auto p = &A::x; // cf-fail
