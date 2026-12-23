/* cf-test
purpose = "Reject tied member and free compound assignment candidates."
clauses = ["over.match.oper","over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  X &operator+=(int);
};
X &operator+=(X &, int);
int main() {
  X x;
  x += 1; // cf-fail
}
