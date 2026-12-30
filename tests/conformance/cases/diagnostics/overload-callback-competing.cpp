/* cf-test
purpose = "Reject two overloads each better for a different argument."
clauses = ["over.ics.rank", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C, int);
int g(int (*)(int), double);
int main() { return g(f, 1); } // cf-fail
