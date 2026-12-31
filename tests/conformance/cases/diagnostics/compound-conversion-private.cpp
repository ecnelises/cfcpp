/* cf-test
purpose = "Check access after ranking a reference conversion."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.member.access"
*/
class V {
  operator int &();
};
void f(V &v) {
  v += 1; // cf-fail
}
