/* cf-test
purpose = "Merely declaring a pointer must not require a virtual function definition."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
template<class T> int S<T>::f() { return 1; }
S<int> *p;
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
