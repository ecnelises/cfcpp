/* cf-test
purpose = "Reject a missing operator declaration."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> int A<int>::operator!() { return 42; } // cf-fail
int main() { return 42; }
