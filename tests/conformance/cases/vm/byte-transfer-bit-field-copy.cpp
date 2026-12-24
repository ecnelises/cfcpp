/* cf-test
purpose = "Transfer the state of an individual bit field to an ordinary byte."
clauses = ["basic.indet", "class.bit"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  S s;
  unsigned char y = s.a;
  return y; // cf-fail
}
