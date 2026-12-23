/* cf-test
purpose = "Match implicit and explicit object parameters when opting out of rewriting."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "diagnose"
code = "E.type.binary"
years = [23, 26]
*/
struct X {
  bool operator==(int) const { return true; }
  bool operator!=(this const X &, int) { return false; }
};
int main() {
  return 1 == X{}; // cf-fail
}
