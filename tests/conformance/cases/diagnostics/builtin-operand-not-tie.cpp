/* cf-test
purpose = "An implicit conversion for negation can tie with a non-member operator."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct D {};
int operator!(D) { return 0; }
struct X {
  operator D() const { return {}; }
  operator int() const { return 1; }
};
int main() { return !X{}; } // cf-fail
