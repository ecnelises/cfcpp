/* cf-test
purpose = "Keep an explicit potentially throwing specification on a scalar equality."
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
  return !noexcept(x == y) ? 42 : 1;
}
