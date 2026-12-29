/* cf-test
purpose = "Respect noexcept(false) in a defaulted member of a class template."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
template<class T> struct X {
  static constexpr bool ok = false;
  static constexpr bool other = true;
  int a;
  bool operator==(const X &) const noexcept(false) = default;
};
int main() {
  X<int> x{}, y{};
  return !noexcept(x == y) ? 42 : 1;
}
