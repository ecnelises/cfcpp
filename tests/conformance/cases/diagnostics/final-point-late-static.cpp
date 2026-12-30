/* cf-test
purpose = "Keep the static member request for the late specialization check."
clauses = ["temp.dep.candidate", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {};
template<class T> struct A {
  static int read() { return 0; }
};
int get() { return A<S>::read(); }
template<> int A<S>::read() { return 42; } // cf-fail
int main() { return get(); }
