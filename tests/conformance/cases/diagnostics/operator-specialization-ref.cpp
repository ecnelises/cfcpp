/* cf-test
purpose = "Reject an unmatched reference qualifier."
clauses = ["temp.expl.spec", "dcl.fct"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> int A<int>::operator*() & { return 42; } // cf-fail
int main() { return 42; }
