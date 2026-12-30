/* cf-test
purpose = "Reject equally ranked conversions to unrelated callback classes."
clauses = ["over.ics.rank", "over.ics.user"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
struct D {
  D(void (*)());
};
int g(C);
int g(D);
int main() { return g(f); } // cf-fail
