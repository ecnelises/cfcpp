/* cf-test
purpose = "Retain a specialized base function across a virtual inheritance override."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
struct D : virtual S<int> {
  int f() override { return 2; }
};
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
