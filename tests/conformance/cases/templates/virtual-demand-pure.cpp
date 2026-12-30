/* cf-test
purpose = "Allow a qualified call to a specialized definition of a pure virtual function."
clauses = ["temp.inst", "class.abstract"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() = 0;
};
struct D : S<int> {
  int f() override { return 1; }
};
template<class T> int S<T>::f() { return 3; }
template<> int S<int>::f() { return 42; }
int main() {
  D d;
  return d.S<int>::f();
}
