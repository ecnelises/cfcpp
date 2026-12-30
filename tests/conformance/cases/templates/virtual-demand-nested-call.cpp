/* cf-test
purpose = "A dependent virtual call can bind at the final instantiation point."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
template<class T> int call(S<T> &s) { return s.f(); }
int k(S<int> &s) { return call(s); }
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
