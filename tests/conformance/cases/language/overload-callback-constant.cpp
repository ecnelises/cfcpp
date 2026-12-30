/* cf-test
purpose = "Evaluate a selected callback through a constant class initializer."
clauses = ["over.match.copy", "expr.const"]
mode = "run"
result = 42
*/
constexpr int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  constexpr C(int (*p)(int)) : n(p(41)) {}
};
constexpr C c = f;
static_assert(c.n == 42);
int main() { return c.n; }
