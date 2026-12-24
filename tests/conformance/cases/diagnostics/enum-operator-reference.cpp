/* cf-test
purpose = "A pair of reference parameters leaves the exact built-in comparison in the candidate set."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
enum class E { a, b };
bool operator==(const E &, const E &) { return false; }
int main() {
  return E::a == E::b; // cf-fail
}
