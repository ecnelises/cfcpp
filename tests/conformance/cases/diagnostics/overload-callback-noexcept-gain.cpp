/* cf-test
purpose = "Reject adding a non-throwing specification to the selected callback."
clauses = ["conv.fctptr", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();

struct C {
  int n;
  C(int (*p)(int) noexcept) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
