/* cf-test
purpose = "A pseudo-destructor cannot end the lifetime of an array."
clauses = ["expr.prim.id.dtor", "expr.ref"]
mode = "diagnose"
code = "E.dtor.type"
*/
using A = int[4];
void bad(A *p) { p->~A(); } // cf-fail
int main() { return 42; }
