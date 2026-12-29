/* cf-test
purpose = "Reject an alias for a different member class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  struct Y {};
  using S = Y;
  struct S *p; // cf-fail
};
int main() { return 42; }
