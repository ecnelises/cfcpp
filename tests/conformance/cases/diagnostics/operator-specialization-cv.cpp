/* cf-test
purpose = "Require the same cv-qualification as the primary declaration."
clauses = ["temp.expl.spec", "dcl.fct"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> int A<int>::operator*() const { return 42; } // cf-fail
int main() { return 42; }
