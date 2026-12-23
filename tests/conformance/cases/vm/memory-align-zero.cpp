/* cf-test
purpose = "Require a nonzero alignment for std::align."
clauses = ["ptr.align"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <memory>
int main() {
  unsigned char bytes[8];
  void *p = bytes;
  std::size_t n = sizeof(bytes);
  std::align(0, 1, p, n); // cf-fail
}
