/* cf-test
purpose = "Keep the first member template request for the late specialization check."
clauses = ["temp.dep.candidate", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {};
struct A {
  template<class T> int read() { return 0; }
};
int get() { return A{}.read<S>(); }
template<> int A::read<S>() { return 42; } // cf-fail
int main() { return get(); }
