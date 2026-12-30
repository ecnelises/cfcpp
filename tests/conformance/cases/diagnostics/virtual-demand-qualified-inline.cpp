/* cf-test
purpose = "A direct qualified call names the inline primary."
clauses = ["temp.expl.spec", "class.virtual"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual int f() { return 1; }
};
int g(S<int> &s) { return s.S<int>::f(); }
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.f();
}
