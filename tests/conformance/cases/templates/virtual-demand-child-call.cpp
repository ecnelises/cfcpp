/* cf-test
purpose = "A direct call to a derived override does not select the base definition."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
struct D : S<int> {
  int f() override { return 1; }
};
int h(D &t) { return t.f(); }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
