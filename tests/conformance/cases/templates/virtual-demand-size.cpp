/* cf-test
purpose = "A call within sizeof does not fix the primary."
clauses = ["temp.expl.spec", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
static_assert(sizeof(((S<int> *)nullptr)->f()) == sizeof(int));
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
