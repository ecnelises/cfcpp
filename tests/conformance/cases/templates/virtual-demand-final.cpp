/* cf-test
purpose = "An unrelated final overrider does not use the overridden body."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
struct D : S<int> {
  int f() final { return 0; }
};
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
