/* cf-test
purpose = "Copying the representation preserves the uninitialized bits in a neighboring field."
clauses = ["class.bit","basic.indet"]
mode = "vm-ub"
code = "E.vm.ub.uninitialized"
[cxx26]
mode = "vm-erroneous"
code = "E.vm.erroneous.uninitialized"
*/
#include <cstring>
struct S {
  unsigned x : 3, y : 5;
};
int main() {
  S s, t;
  s.x = 2;
  std::memcpy(&t, &s, sizeof(S));
  return t.y; // cf-fail
}
