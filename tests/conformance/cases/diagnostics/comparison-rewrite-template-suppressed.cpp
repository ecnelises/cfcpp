/* cf-test
purpose = "Corresponding operator templates opt out even before specialization."
clauses = ["over.match.oper", "over.match.best"]
mode = "diagnose"
code = "E.type.binary"
*/
struct X {};
template <class T> bool operator==(X, T) { return true; }
template <class U> bool operator!=(X, U) { return false; }
int main() {
  return 1 == X{}; // cf-fail
}
