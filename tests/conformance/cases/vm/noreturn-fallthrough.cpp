/* cf-test
purpose = "Falling off a void noreturn function also returns normally"
clauses = ["dcl.attr.noreturn", "stmt.return"]
mode = "vm-ub"
code = "E.vm.ub.noreturn"
*/
void quit [[noreturn]] () {} // cf-fail
int main() { quit(); }
