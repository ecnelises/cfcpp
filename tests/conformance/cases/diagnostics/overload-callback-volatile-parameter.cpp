/* cf-test
purpose = "Reject an indirect binding to a volatile const class lvalue reference."
clauses = ["dcl.init.ref", "over.ics.ref"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(const volatile C &c) { return c.n; }
int main() { return g(&f); } // cf-fail
