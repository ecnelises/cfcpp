/* cf-test
purpose = "Inherit the ambiguity through a base class."
clauses = ["basic.scope.scope", "class.member.lookup"]
mode = "diagnose"
code = "E.class.ambiguous"
years = [26]
*/
struct B {
  int _;
  int _;
};
struct D : B {};
int main() {
  D x;
  return x._; // cf-fail
}
