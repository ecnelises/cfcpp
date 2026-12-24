/* cf-test
purpose = "A byte read from dynamic storage remains indeterminate after assignment."
clauses = ["basic.indet", "expr.new"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
int main() {
  auto p = new unsigned char;
  unsigned char y = *p;
  delete p;
  return y; // cf-fail
}
