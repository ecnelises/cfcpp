/* cf-test
purpose = "A block scope constinit binding requires static or thread storage duration."
clauses = ["dcl.pre", "dcl.struct.bind", "dcl.constinit"]
mode = "diagnose"
code = "E.init.constinit"
years = [26]
*/
void f() {
  int values[]{42};
  constinit auto [n] = values; // cf-fail
}
