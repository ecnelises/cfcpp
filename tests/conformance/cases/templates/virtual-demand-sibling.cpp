/* cf-test
purpose = "A call to a sibling function can bind the specialized final overrider."
clauses = ["temp.inst", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
int h(S<int> &a) { return a.g(); }
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
