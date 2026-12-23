/* cf-test
purpose = "Reject a mutable lvalue reference bound to a list result"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct X {
  int n;
};
int main() {
  X &x{42}; // cf-fail
}
