/* cf-test
purpose = "Do not force a dependent qualified static member in an unused exception specification."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct X {
  static constexpr int q = sizeof(T);
  int f() const noexcept(X<T>::q) { return 42; }
};
int main() {
  X<int> x;
  return sizeof(x) ? 42 : 1;
}
