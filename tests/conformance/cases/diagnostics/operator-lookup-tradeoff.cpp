/* cf-test
purpose = "No best operator exists when each candidate wins on a different operand."
clauses = ["over.match.oper","over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  int operator+(long) { return 1; }
};
int operator+(const X &, int) { return 2; }
int main() {
  X x;
  return x + 1; // cf-fail
}
