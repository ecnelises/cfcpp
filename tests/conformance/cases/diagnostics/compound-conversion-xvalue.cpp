/* cf-test
purpose = "Do not update an xvalue returned by a conversion."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct V {
  operator int &&();
};
void f(V v) {
  v += 1; // cf-fail
}
