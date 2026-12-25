/* cf-test
purpose = "Keep a row bound through a relocation in static storage."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
int a[2][2]{{1,40},{2,42}};
int* const p = a[0];
int main() {
  return p[2]; // cf-fail
}
