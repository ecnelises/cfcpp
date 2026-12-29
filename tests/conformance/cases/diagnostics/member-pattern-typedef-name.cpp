/* cf-test
purpose = "Reject an elaborated type naming a previous typedef."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> struct X {
  typedef T S;
  struct S *p; // cf-fail
};
int main() { return 42; }
