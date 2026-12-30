/* cf-test
purpose = "Reject specialization after a virtual call with an inline primary definition."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual int f() { return 1; }
};
int g(S<int> &s) { return s.f(); }
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
