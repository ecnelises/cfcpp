/* cf-test
purpose = "Keep a non-throwing explicit conversion and its comparison non-throwing."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct B {
  explicit operator bool() const noexcept { return true; }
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
  return noexcept(i == j) && i == j ? 42 : 1;
}
