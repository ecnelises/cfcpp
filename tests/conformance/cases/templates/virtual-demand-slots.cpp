/* cf-test
purpose = "Dispatch through the same base reference to the specialization and the override."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
struct Child : S<int> {
  int f() override { return 19; }
};
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int call(S<int> &s) { return s.f(); }
int main() {
  S<int> a;
  Child b;
  return call(a) == 42 && call(b) == 19 ? 42 : 0;
}
