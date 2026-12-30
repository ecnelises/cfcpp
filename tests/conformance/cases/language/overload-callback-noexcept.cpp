/* cf-test
purpose = "Match a non-throwing function against a non-throwing parameter."
clauses = ["conv.fctptr", "over.over"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n + 1; }
void f();

struct C {
  int n;
  C(int (*p)(int) noexcept) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(&f); }
