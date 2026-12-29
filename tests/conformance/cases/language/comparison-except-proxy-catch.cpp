/* cf-test
purpose = "Catch an exception raised by a comparison result's contextual conversion."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct B {
  explicit operator bool() const { throw 42; }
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
  if (noexcept(i == j))
    return 1;
  try {
    return i == j;
  } catch (int x) {
    return x;
  }
}
