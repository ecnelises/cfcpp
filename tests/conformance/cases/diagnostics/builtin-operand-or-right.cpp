/* cf-test
purpose = "Include the right contextual bool conversion in disjunction."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct D {};
int operator||(bool, D) { return 0; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return true; }
};
int main() { return false || X{}; } // cf-fail
