/* cf-test
purpose = "The unparenthesized comma in a subscript separates arguments beginning in C++23"
clauses = ["expr.sub","over.sub"]
mode = "diagnose"
[cxx20]
mode = "run"
result = 42
[cxx23]
code = "E.subscript.arity"
[cxx26]
code = "E.subscript.arity"
*/
int main() {
  int a[2] = {0, 42};
  return a[0, 1]; // cf-fail
}
