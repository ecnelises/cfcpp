/* cf-test
purpose = "Reject throwing an object of incomplete type."
clauses = ["stmt.if", "expr.throw"]
mode = "diagnose"
code = "E.throw.type"
*/
struct X;
int main() {
  if constexpr (false)
    throw *(X *)0; // cf-fail
  return 42;
}
