/* cf-test
purpose = "A bit-field cannot be used as an offsetof designator."
clauses = ["class.bit","support.types.layout"]
mode = "diagnose"
code = "E.bitfield.address"
*/
#include <cstddef>
struct S {
  unsigned x : 3;
};
int main() {
  return offsetof(S, x); // cf-fail
}
