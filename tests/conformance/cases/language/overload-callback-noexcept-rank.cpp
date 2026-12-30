/* cf-test
purpose = "Prefer the constructor retaining the non-throwing function pointer."
clauses = ["conv.fctptr", "over.ics.rank"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n + 1; }
void f();

struct C {
  int n;
  C(int (*)(int)) : n(1) {}
  C(int (*p)(int) noexcept) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
