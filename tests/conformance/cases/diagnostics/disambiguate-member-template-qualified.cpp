/* cf-test
purpose = "Retain a disambiguator after the member qualifier when a field is found."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct X {
  int f = 1;
};
int main() {
  X x;
  return x.X::template f < 3 ? 42 : 0; // cf-fail
}
