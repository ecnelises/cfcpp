/* cf-test
purpose = "Propagate an explicitly throwing equality through a rewritten inequality."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct X {
  static constexpr bool ok = false;
  static constexpr bool other = true;
  int a;
  bool operator==(const X &) const noexcept(false) = default;
};
int main() {
  X x{}, y{};
  return !noexcept(x != y) ? 42 : 1;
}
