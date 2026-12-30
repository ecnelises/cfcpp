/* cf-test
purpose = "Declaring a non-template derived class does not require the primary body."
clauses = ["temp.inst", "class.derived"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
struct Child : S<int> {};
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
