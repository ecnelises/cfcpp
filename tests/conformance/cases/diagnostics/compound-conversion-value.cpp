/* cf-test
purpose = "Do not write a promoted value back through a converting constructor."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct V {
  operator int();
  V(int);
};
void f(V &v) {
  v += 1; // cf-fail
}
