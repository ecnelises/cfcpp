/* cf-test
purpose = "An overloaded addition alone does not supply compound assignment."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct V {};
V operator+(V, int);
void f(V v) {
  v += 1; // cf-fail
}
