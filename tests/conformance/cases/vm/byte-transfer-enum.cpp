/* cf-test
purpose = "An unrelated enum with the same underlying type cannot carry an unknown value."
clauses = ["basic.indet", "conv.lval"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
enum class Byte : unsigned char {};
int main() {
  Byte b;
  Byte c = b; // cf-fail
  return 42;
}
