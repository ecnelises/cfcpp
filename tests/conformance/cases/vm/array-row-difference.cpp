/* cf-test
purpose = "Pointers to elements of separate rows belong to distinct arrays."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "vm-ub"
code = "E.vm.ub.pointer-difference"
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  return &a[1][0] - &a[0][0]; // cf-fail
}
