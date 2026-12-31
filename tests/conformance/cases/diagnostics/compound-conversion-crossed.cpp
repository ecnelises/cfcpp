/* cf-test
purpose = "Reject crossed rankings between a member operator and a built-in candidate."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct V {
  int n = 0;
  operator int &() { return n; }
  int operator+=(double) { return 42; }
};
int main() {
  V v;
  return v += 1; // cf-fail
}
