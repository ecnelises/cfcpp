/* cf-test
purpose = "Reject equally good conversions to different writable references."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct V {
  operator int &();
  operator short &();
};
void f(V &v) {
  v += 1; // cf-fail
}
