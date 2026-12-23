/* cf-test
purpose = "A corresponding inequality prevents reversed equality lookup."
clauses = ["over.match.oper", "over.match.best"]
mode = "diagnose"
code = "E.type.binary"
*/
struct X {};
bool operator==(X, int) { return true; }
bool operator!=(X, int) { return false; }
int main() {
  return 1 == X{}; // cf-fail
}
