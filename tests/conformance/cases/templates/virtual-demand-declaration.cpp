/* cf-test
purpose = "Let a specialized declaration supply the body used by an intervening call."
clauses = ["temp.expl.spec", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
static_assert(sizeof(S<int>) > 0);
template<> int S<int>::f();
int call(S<int> &s) { return s.f(); }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
