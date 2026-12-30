/* cf-test
purpose = "Reject an invalid reference result through a null pointer."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr const int &pass(const int *p) { return *p; } // cf-fail
constexpr int f() {
  pass(nullptr);
  return 42;
}
static_assert(f() == 42);
int main() { return 0; }
