/* cf-test
purpose = "An equally good unary member and free operator are ambiguous."
clauses = ["over.unary","over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  int operator-() const { return 1; }
};
int operator-(const X &) { return 2; }
int main() {
  X x;
  return -x; // cf-fail
}
