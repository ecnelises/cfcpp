/* cf-test
purpose = "Diagnose incomparable conversions in the original and reversed candidates."
clauses = ["over.match.oper", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  bool operator==(const X &) { return true; }
};
int main() {
  X x, y;
  return x == y; // cf-fail
}
