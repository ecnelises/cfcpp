/* cf-test
purpose = "Preserve a false exception condition on a defaulted friend in a template."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
template<class T> struct X {
  static constexpr bool ok = false;
  static constexpr bool other = true;
  int a;
  friend bool operator==(const X &, const X &) noexcept(X::ok) = default;
};
int main() {
  X<int> x{}, y{};
  return !noexcept(x == y) ? 42 : 1;
}
