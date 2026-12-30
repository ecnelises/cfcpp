/* cf-test
purpose = "Complete a specialization after the primary member definition."
clauses = ["temp.expl.spec", "temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
template<class T> int S<T>::f() { return 1; }
static_assert(sizeof(S<int>) > 0);
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
