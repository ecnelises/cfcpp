/* cf-test
purpose = "Require const on intermediate pointer levels even for a volatile reference"
clauses = ["dcl.init.ref","conv.qual"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  int i = 42;
  int *p = &i;
  const int *volatile &r = p; // cf-fail
  return *r;
}
