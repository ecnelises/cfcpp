/* cf-test
purpose = "Rewrite inequality through the selected template member without replacing its exception specification."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
template<class T> struct X {
  static constexpr bool ok = false;
  static constexpr bool other = true;
  int a;
  bool operator==(const X &) const noexcept(X::ok) = default;
};
int main() {
  X<int> x{}, y{};
  return !noexcept(x != y) ? 42 : 1;
}
