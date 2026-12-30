/* cf-test
purpose = "Reject an unresolved overload set as the source of a boolean constructor argument."
clauses = ["over.match.copy", "over.over"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(bool p) : n(42) {}
};
int g(C c) { return c.n; }
int main() { return g(f); } // cf-fail
