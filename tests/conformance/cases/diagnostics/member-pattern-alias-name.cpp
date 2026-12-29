/* cf-test
purpose = "Reject an elaborated type naming a dependent alias."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  using S = T;
  struct S *p; // cf-fail
};
int main() { return 42; }
