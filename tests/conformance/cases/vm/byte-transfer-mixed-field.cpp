/* cf-test
purpose = "An unknown indeterminate field dominates erroneous bits in a whole-byte read."
clauses = ["basic.indet", "class.bit", "bit.cast"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
*/
#include <bit>
struct S {
  unsigned char a : 3, b : 5;
};
int main() {
  S s;
  auto p = new unsigned char;
  s.b = *p;
  delete p;
  unsigned char y = std::bit_cast<unsigned char>(s);
  return y; // cf-fail
}
