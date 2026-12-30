/* cf-test
purpose = "Reject specialization after a direct call preceding the primary definition."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual int f();
};
int g(S<int> &s) { return s.f(); }
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
