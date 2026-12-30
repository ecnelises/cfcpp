/* cf-test
purpose = "Reject two implicit class conversions for one function argument."
clauses = ["class.conv.ctor", "over.best.ics"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
struct D {
  D(C);
};
int g(D);
int main() { return g(f); } // cf-fail
