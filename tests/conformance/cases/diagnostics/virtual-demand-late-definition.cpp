/* cf-test
purpose = "Reject specialization after an ordinary call with the definition visible."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual int f();
};
template<class T> int S<T>::f() { return 1; }
int g(S<int> &s) { return s.f(); }
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
