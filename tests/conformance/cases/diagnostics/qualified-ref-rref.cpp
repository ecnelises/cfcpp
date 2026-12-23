/* cf-test
purpose = "Do not turn a pointer lvalue into a related rvalue by qualification alone"
clauses = ["dcl.init.ref","conv.qual"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int i = 42;
  int *p = &i;
  const int *&&r = p; // cf-fail
  return *r;
}
