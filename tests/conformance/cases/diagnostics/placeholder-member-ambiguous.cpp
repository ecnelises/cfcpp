/* cf-test
purpose = "Reject ambiguous class member access."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct X {
  int _;
  long _;
};
int main() {
  X x{1, 2};
  return x._; // cf-fail
}
