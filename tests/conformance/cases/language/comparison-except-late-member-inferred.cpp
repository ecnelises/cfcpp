/* cf-test
purpose = "Keep a plain equality declaration potentially throwing before and after its out-of-class default definition."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct X {
  int a;
  bool operator==(const X &) const;
};
X x{}, y{};
bool before() { return !noexcept(x == y); }
bool X::operator==(const X &) const = default;
int main() { return before() && !noexcept(x == y) ? 42 : 1; }
