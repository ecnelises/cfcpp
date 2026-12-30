/* cf-test
purpose = "Complete the class before the out-of-line primary definition and specialization."
clauses = ["temp.expl.spec", "temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
static_assert(sizeof(S<int>) > 0);
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
