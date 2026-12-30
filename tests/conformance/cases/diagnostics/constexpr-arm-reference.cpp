/* cf-test
purpose = "Reject a non-const lvalue reference bound to a temporary."
clauses = ["stmt.if", "dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    int &x = 1; // cf-fail
  }
  return v;
}
