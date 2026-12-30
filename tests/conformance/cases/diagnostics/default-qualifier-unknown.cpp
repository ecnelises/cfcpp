/* cf-test
purpose = "Reject an unknown qualifier even when a parameter has that name."
clauses = ["dcl.fct.default", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct S {
  int f(int E = E::v) { return E; } // cf-fail
};
int main() { return S{}.f(); }
