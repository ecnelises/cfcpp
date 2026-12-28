/* cf-test
purpose = "A qualified destructor call cannot end in a spliced type."
clauses = ["expr.prim.id.dtor", "expr.prim.id.qual"]
years = [26]
mode = "diagnose"
code = "E.dtor.type"
*/
#include <meta>
struct A {};
void bad(A *p) { p->A::~[:^^A:](); } // cf-fail
int main() { return 42; }
