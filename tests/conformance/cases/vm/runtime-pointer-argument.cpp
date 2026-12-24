/* cf-test
purpose = "Check the parameter widths of indirect C library calls."
clauses = ["expr.call", "cstring.syn"]
mode = "vm-ub"
code = "E.vm.ub.call-type"
*/
#include <cstring>
using Wrong = void *(*)(void *, int, unsigned);
int main() {
  char buffer[1];
  auto bad = reinterpret_cast<Wrong>(&std::memset);
  bad(buffer, 42, 1); // cf-fail
  return 0;
}
