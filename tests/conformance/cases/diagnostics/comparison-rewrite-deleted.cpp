/* cf-test
purpose = "A better reversed match participates even if deleted."
clauses = ["over.match.oper", "over.match.best"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {};
bool operator==(X, long) { return true; }
bool operator==(int, X) = delete;
int main() {
  return X{} == 1; // cf-fail
}
