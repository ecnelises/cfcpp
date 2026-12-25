/* cf-test
purpose = "A normal return through a function pointer violates the first noreturn declaration"
clauses = ["dcl.attr.noreturn", "stmt.return"]
mode = "vm-ub"
code = "E.vm.ub.noreturn"
*/
[[noreturn]] int f();
int f() {
  return 42; // cf-fail
}
int main() {
  int (*p)() = f;
  return p();
}
