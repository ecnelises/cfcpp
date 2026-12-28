/* cf-test
purpose = "A pseudo-destructor must designate the type of the scalar operand."
clauses = ["expr.prim.id.dtor", "expr.ref"]
mode = "diagnose"
code = "E.dtor.type"
*/
template<class T> using Value = T;
void bad(int *p) { p->~Value<long>(); } // cf-fail
