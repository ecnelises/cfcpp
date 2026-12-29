/* cf-test
purpose = "Observe a potentially throwing equality before and after its out-of-class default definition."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct X {
  int a;
  bool operator==(const X &) const noexcept(false);
};
X x{}, y{};
static_assert(!noexcept(x == y));
bool X::operator==(const X &) const noexcept(false) = default;
int main() { return !noexcept(x == y) ? 42 : 1; }
