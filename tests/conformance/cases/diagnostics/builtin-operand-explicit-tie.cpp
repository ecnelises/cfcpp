/* cf-test
purpose = "Include an explicit bool conversion when ranking negation candidates."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct D {};
int operator!(D) { return 42; }
struct X {
  operator D() const { return {}; }
  explicit operator bool() const { return true; }
};
int main() { return !X{}; } // cf-fail
