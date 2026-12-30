/* cf-test
purpose = "An out-of-class definition with a different parameter type has no matching member."
clauses = ["temp.fct", "temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
struct S {
  template<class T> T f(T);
};
template<class T> T(S::f)(T *) { return 42; } // cf-fail
int main() {}
