/* cf-test
purpose = "Diagnose a deleted member even when a built-in candidate exists."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct V {
  operator int &();
  void operator+=(int) = delete;
};
void f(V &v) {
  v += 1; // cf-fail
}
