/* cf-test
purpose = "Reject an evaluated reference to the previous parameter."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
struct S {
  enum class E { v = 42 } E;
  S(enum E E = E::v, enum E value = E) : E(value) {} // cf-fail
};
int main() { return int(S{}.E); }
