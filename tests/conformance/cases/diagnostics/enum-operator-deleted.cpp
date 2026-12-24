/* cf-test
purpose = "Rank a deleted exact overload before reporting its use."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "diagnose"
code = "E.overload.deleted"
*/
enum class E { a, b };
bool operator==(E, E) = delete;
int main() {
  return E::a == E::b; // cf-fail
}
