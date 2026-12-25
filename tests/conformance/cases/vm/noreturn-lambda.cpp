/* cf-test
purpose = "A front attribute applies to the lambda call operator"
clauses = ["dcl.attr.noreturn", "expr.prim.lambda"]
mode = "vm-ub"
code = "E.vm.ub.noreturn"
years = [23, 26]
*/
int main() {
  auto quit = [] [[noreturn]] () {
    return; // cf-fail
  };
  quit();
}
