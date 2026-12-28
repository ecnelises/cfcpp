/* cf-test
purpose = "A decltype qualifier cannot directly precede a destructor name from C++23."
clauses = ["expr.prim.id.dtor", "expr.prim.id.qual"]
years = [23, 26]
mode = "diagnose"
code = "E.dtor.type"
*/
struct S {};
void bad(S *p) { p->decltype(S{})::~S(); } // cf-fail
int main() { return 42; }
