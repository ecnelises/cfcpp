/* cf-test
purpose = "Reject a missing const at a deeper pointer layer"
clauses = ["dcl.init.ref","conv.qual"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int a = 42;
  int *p = &a;
  int **pp = &p;
  const int **const &r = pp; // cf-fail
  return **r;
}
