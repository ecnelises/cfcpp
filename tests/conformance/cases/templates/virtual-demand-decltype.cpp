/* cf-test
purpose = "A call in decltype is unevaluated."
clauses = ["temp.expl.spec", "dcl.type.decltype"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
using X = decltype(((S<int> *)nullptr)->f());
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
