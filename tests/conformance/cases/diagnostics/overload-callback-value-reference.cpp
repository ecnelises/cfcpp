/* cf-test
purpose = "Reject indistinguishable by-value and const reference conversions."
clauses = ["over.ics.rank", "over.ics.ref"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int g(const C &) { return 1; }
int main() { return g(f); } // cf-fail
