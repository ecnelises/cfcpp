/* cf-test
purpose = "A rewritten equality cannot return a reference to bool."
clauses = ["over.match.oper", "over.match.best"]
mode = "diagnose"
code = "E.compare.equality"
*/
struct X {};
bool &operator==(X, int);
int main() {
  return 1 == X{}; // cf-fail
}
