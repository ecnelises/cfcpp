/* cf-test
purpose = "An ordinary function body does not introduce a templated entity for a structured binding pack."
clauses = ["dcl.pre", "dcl.struct.bind", "temp.pre"]
mode = "diagnose"
code = "E.binding.pack"
years = [26]
*/
void f() {
  int values[2]{};
  auto [...names] = values; // cf-fail
}
