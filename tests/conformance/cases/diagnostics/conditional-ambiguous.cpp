/* cf-test
purpose = "Implicit conversion sequences in both directions make a conditional ill-formed"
clauses = ["expr.cond","class.conv.ctor","class.conv.fct"]
mode = "diagnose"
code = "E.type.conditional"
*/
struct A{A(int);operator int() const;};
int f(A a){return false ? a : 0;} // cf-fail
