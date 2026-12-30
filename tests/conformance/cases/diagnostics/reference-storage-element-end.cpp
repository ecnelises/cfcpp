/* cf-test
purpose = "Reject a past-the-end pointer dereference used for an aggregate reference member."
clauses = ["dcl.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct R {
  const int &r;
};
constexpr int a[] = {0, 1};
constexpr R r{*(a + 2)}; // cf-fail
int main() { return 0; }
