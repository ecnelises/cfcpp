/* cf-test
purpose = "Observe the written non-throwing specification on both sides of a friend definition."
clauses = ["except.spec", "class.compare.default", "class.eq"]
mode = "run"
result = 42
*/
struct X {
  int a;
  friend bool operator==(const X &, const X &) noexcept;
};
X x{}, y{};
bool before() { return noexcept(x == y); }
bool operator==(const X &, const X &) noexcept = default;
int main() { return before() && noexcept(x == y) ? 42 : 1; }
