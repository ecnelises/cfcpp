/* cf-test
purpose = "A reference binding still needs a known array bound to determine its size."
clauses = ["dcl.struct.bind"]
mode = "diagnose"
code = "E.binding.array"
*/
extern int values[];
void f() {
  auto &[a, b] = values; // cf-fail
}
