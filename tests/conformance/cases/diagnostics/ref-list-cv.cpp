/* cf-test
purpose = "Forbid dropping const across an array bound conversion"
clauses = ["dcl.init.list","dcl.init.ref","dcl.array"]
mode = "diagnose"
code = "E.type.reference"
*/
int main() {
  const int a[2]{40, 2};
  int(&r)[] = a; // cf-fail
}
