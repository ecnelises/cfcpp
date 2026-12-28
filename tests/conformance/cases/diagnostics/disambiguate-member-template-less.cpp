/* cf-test
purpose = "Reject a disambiguated data member before a less-than comparison."
clauses = ["temp.names", "expr.ref"]
mode = "diagnose"
code = "E.template"
*/
struct X {
  int a = 1;
};
int main() {
  X x;
  return x.template a < 2 ? 42 : 0; // cf-fail
}
