/* cf-test
purpose = "A mutable pointer reference cannot bind the prvalue result."
clauses = ["over.built", "dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int *p = nullptr;
  int *&r = +p; // cf-fail
  return r ? 0 : 42;
}
