/* cf-test
purpose = "Reject a discarded value return in a constructor."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "diagnose"
code = "E.return"
*/
struct C {
  C() {
    if constexpr (false)
      return 1; // cf-fail
  }
};
int main() {
  C c;
  return 42;
}
