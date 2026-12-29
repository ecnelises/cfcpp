/* cf-test
purpose = "Include a potentially throwing temporary destructor in defaulted equality."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct B {
  explicit operator bool() const noexcept { return true; }
  ~B() noexcept(false) {}
};
struct Y {
  B operator==(const Y &) const noexcept { return {}; }
};
struct X {
  Y a;
  bool operator==(const X &) const = default;
};
int main() {
  X i{}, j{};
  return !noexcept(i == j) && i == j ? 42 : 1;
}
