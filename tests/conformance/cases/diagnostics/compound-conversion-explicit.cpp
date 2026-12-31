/* cf-test
purpose = "Exclude an explicit conversion to a writable reference."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct V {
  explicit operator int &();
};
void f(V v) {
  v += 1; // cf-fail
}
