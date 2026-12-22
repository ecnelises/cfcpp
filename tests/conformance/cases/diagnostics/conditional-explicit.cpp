/* cf-test
purpose = "An explicit conversion cannot supply the other operand of a conditional"
clauses = ["expr.cond","class.conv.fct"]
mode = "diagnose"
code = "E.type.conditional"
*/
struct A{explicit operator int() const;};
int f(A a){return true ? a : 1;} // cf-fail
