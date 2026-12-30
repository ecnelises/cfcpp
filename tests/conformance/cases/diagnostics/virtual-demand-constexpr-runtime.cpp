/* cf-test
purpose = "An ordinary call still selects a constexpr virtual definition."
clauses = ["temp.expl.spec", "dcl.constexpr"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual constexpr int f() { return 7; }
  virtual int g() { return f(); }
};
int callee(S<int> &s) { return s.f(); }
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.g();
}
