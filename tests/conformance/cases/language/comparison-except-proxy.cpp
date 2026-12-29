/* cf-test
purpose = "Account for a throwing conversion of a subobject comparison result to bool."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct B {
  operator bool() const noexcept(false) { return true; }
};
struct Y {
  B operator==(const Y &) const noexcept { return {}; }
};
struct X {
  Y a[2];
  bool operator==(const X &) const = default;
};
int main() {
  X i{}, j{};
  return !noexcept(i == j) && i == j ? 42 : 1;
}
