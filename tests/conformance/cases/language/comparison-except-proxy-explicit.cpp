/* cf-test
purpose = "Include an explicit bool conversion when classifying a friend array comparison."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct B {
  explicit operator bool() const noexcept(false) { return true; }
};
struct Y {
  B operator==(const Y &) const noexcept { return {}; }
};
struct X {
  Y a[2];
  friend bool operator==(const X &, const X &) = default;
};
int main() {
  X i{}, j{};
  return !noexcept(i == j) && i == j ? 42 : 1;
}
