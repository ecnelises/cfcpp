/* cf-test
purpose = "Allow the selected function pointer to lose its non-throwing specification."
clauses = ["conv.fctptr", "over.over"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n + 1; }
void f();

struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
