/* cf-test
purpose = "A lexical alternative must still designate the type of the receiver."
clauses = ["basic.lookup.qual", "expr.prim.id.dtor", "temp.alias"]
mode = "diagnose"
code = "E.dtor.type"
*/
struct S {
  template<class, class> using Self = S;
};
template<class T> using Self = T;
void bad(S *p) {
  p->~Self<long>(); // cf-fail
}
