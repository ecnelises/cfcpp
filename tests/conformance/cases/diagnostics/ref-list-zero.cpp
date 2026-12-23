/* cf-test
purpose = "Reject an empty array when the temporary bound has to be deduced"
clauses = ["dcl.init.list","dcl.init.ref","dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
int main() {
  const int(&x)[] = {}; // cf-fail
}
