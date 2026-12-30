/* cf-test
purpose = "Discard a saved out-of-line primary body on specialization."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
template<class T> int S<T>::f() { return T::bad; }
static_assert(sizeof(S<int>) > 0);
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
