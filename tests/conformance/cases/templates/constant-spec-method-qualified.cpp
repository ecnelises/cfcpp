/* cf-test
purpose = "A qualified static data member of value one is a valid condition."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct X {
  static constexpr int q = sizeof(T);
  int f() const noexcept(X<T>::q) { return 42; }
};
int main() { return noexcept(X<char>{}.f()) ? 42 : 1; }
