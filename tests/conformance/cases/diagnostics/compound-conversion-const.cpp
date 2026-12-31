/* cf-test
purpose = "Exclude a reference to const from the destination set."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
struct V {
  operator const int &() const;
};
void f(V v) {
  v += 1; // cf-fail
}
