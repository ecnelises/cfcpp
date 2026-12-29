/* cf-test
purpose = "Evaluate a static constant in the exception specification of a defaulted hidden friend."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct X {
  static constexpr bool ok = false;
  static constexpr bool other = true;
  int a;
  friend bool operator==(const X &, const X &) noexcept(X::ok) = default;
};
int main() {
  X x{}, y{};
  return !noexcept(x == y) ? 42 : 1;
}
