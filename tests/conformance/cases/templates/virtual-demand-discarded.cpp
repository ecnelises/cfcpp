/* cf-test
purpose = "A discarded call does not commit to a virtual member definition."
clauses = ["temp.expl.spec", "stmt.if"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
int h(S<int> &a) {
  if constexpr (false)
    return a.f();
  return 1;
}
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
