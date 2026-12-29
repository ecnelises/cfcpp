/* cf-test
purpose = "Diagnose conflicting elaborated class keys at definition time."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  struct S *p;
  union S *q; // cf-fail
};
int main() { return 42; }
