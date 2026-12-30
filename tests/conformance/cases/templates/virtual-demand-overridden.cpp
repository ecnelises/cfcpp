/* cf-test
purpose = "Overriding a base method is not a call to that method."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f();
};
struct Child : S<int> {
  int f() override { return 0; }
};
template<class T> int S<T>::f() { return 1; }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
