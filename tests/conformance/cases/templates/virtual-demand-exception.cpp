/* cf-test
purpose = "Inspect the exception specification without requiring the definition."
clauses = ["temp.expl.spec", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 7; }
  virtual int g() { return f(); }
};
static_assert(!noexcept(((S<int> *)nullptr)->f()));
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.g();
}
