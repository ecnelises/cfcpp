/* cf-test
purpose = "Reject a reference to the current parameter."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = E) : E(E) {} // cf-fail
};
int main() { return int(S{}.E); }
