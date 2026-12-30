/* cf-test
purpose = "Preserve the address of a mutable member without reading it."
clauses = ["expr.const", "dcl.ref"]
mode = "run"
result = 42
*/
struct S {
  mutable int x;
  int y;
};
constexpr S s{4, 42};
constexpr const int &pass(const int &x) { return x; }
constexpr auto &r = pass(s.x);
static_assert(&r == &s.x);
int main() { return s.y; }
