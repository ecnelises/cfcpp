/* cf-test
purpose = "An element pointer cannot move into the preceding row."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  return *(&a[1][0] - 1); // cf-fail
}
