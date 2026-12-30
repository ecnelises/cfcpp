/* cf-test
purpose = "Completing a virtual base does not select its primary definition."
clauses = ["temp.inst", "class.derived"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
struct D : virtual S<int> {};
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
