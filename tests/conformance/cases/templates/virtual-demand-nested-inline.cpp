/* cf-test
purpose = "Bind the specialized inline member inside a dependent call."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 1; }
};
template<class T> int call(S<T> &s) { return s.f(); }
int k(S<int> &s) { return call(s); }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
