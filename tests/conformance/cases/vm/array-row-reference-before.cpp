/* cf-test
purpose = "Decay through a reference still enforces the inner array bounds."
clauses = ["conv.array", "expr.add", "expr.sub"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
int main() {
  int a[2][2]{{1,40},{2,42}};
  int (&row)[2] = a[1];
  return row[-1]; // cf-fail
}
