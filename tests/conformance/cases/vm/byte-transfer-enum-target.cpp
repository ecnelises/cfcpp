/* cf-test
purpose = "Converting to an unrelated fixed enum with matching representation uses the value."
clauses = ["basic.indet", "expr.static.cast"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
enum class Byte : unsigned char {};
int main() {
  unsigned char b;
  Byte y = static_cast<Byte>(b); // cf-fail
  return 42;
}
