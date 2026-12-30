/* cf-test
purpose = "Avoid checking a dependent primary definition that is replaced after class completion."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
static_assert(sizeof(S<int>) > 0);
template<class T> int S<T>::f() { return T::bad; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
