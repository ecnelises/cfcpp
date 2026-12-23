/* cf-test
purpose = "Reject equal conversions to a member and a free binary operator."
clauses = ["over.match.oper","over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  int operator+(int) const { return 1; }
};
int operator+(const X &, int) { return 2; }
int main() {
  X x;
  return x + 1; // cf-fail
}
