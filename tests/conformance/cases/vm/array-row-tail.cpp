/* cf-test
purpose = "Reading one past a row cannot use storage from the following row."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  return a[0][2]; // cf-fail
}
