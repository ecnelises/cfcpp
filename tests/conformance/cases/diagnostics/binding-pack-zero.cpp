/* cf-test
purpose = "Even a structured binding pack of size zero must be declared in a templated context."
clauses = ["dcl.pre", "dcl.struct.bind", "temp.pre"]
mode = "diagnose"
code = "E.binding.pack"
years = [26]
*/
struct Single { int n; };
auto [n, ...nothing] = Single{42}; // cf-fail
