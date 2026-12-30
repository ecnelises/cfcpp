/* cf-test
purpose = "A constant evaluation requiring the definition precedes specialization."
clauses = ["temp.expl.spec", "expr.const"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {
  virtual constexpr int f() { return 7; }
  virtual int g() { return f(); }
};
constexpr int n = S<int>{}.f();
template<> int S<int>::f() { return 42; } // cf-fail
int main() {
  S<int> s;
  return s.g();
}
