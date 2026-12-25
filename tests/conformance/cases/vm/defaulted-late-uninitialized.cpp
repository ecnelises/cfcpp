/* cf-test
purpose = "A user-provided defaulted default constructor omits the value-initialization zeroing step."
clauses = ["dcl.fct.def.default", "dcl.init", "basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
struct X { int n; X(); };
X::X() = default;
int main() {
  auto p = new X{};
  return p->n; // cf-fail
}
