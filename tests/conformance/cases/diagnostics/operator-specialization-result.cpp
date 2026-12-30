/* cf-test
purpose = "Require the return type of the instantiated member declaration."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> long A<int>::operator*() { return 42; } // cf-fail
int main() { return 42; }
