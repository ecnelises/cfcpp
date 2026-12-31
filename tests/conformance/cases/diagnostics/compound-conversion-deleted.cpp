/* cf-test
purpose = "Diagnose a deleted conversion chosen for a built-in assignment."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct V {
  operator int &() = delete;
};
void f(V v) {
  v += 1; // cf-fail
}
