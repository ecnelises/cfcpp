/* cf-test
purpose = "Include the left contextual bool conversion in conjunction."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct D {};
int operator&&(D, bool) { return 0; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return true; }
};
int main() { return X{} && true; } // cf-fail
