/* cf-test
purpose = "The call to an abbreviated function template retains its declarator attribute"
clauses = ["dcl.attr.noreturn", "dcl.fct"]
mode = "vm-ub"
code = "E.vm.ub.noreturn"
*/
void f [[noreturn]] (auto) {
  return; // cf-fail
}
int main() { f(0); }
