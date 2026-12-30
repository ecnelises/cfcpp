/* cf-test
purpose = "Construct through new without directly using the virtual member."
clauses = ["temp.expl.spec", "expr.new"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
S<int> *make() { return new S<int>; }
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
