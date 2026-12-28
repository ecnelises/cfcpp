/* cf-test
purpose = "Reject a null referent while materializing the identity of an immediate result."
clauses = ["expr.const", "dcl.ref"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr int value = 42;
consteval const int &select_value(const int *p) { return *p; }
int main() {
  return select_value(nullptr); // cf-fail
}
