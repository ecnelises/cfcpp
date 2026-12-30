/* cf-test
purpose = "Reject an unknown enumerator after resolving the qualifier."
clauses = ["dcl.fct.default", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = E::missing) : E(E) {} // cf-fail
};
int main() { return int(S{}.E); }
