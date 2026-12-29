/* cf-test
purpose = "Preserve the type of a friend equality with no exception specification across out-of-class defaulting."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct X {
  int a;
  friend bool operator==(const X &, const X &);
};
X x{}, y{};
bool before() { return !noexcept(x == y); }
bool operator==(const X &, const X &) = default;
int main() { return before() && !noexcept(x == y) ? 42 : 1; }
