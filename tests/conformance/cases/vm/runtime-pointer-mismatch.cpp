/* cf-test
purpose = "Reject an incompatible result type on an indirect C call."
clauses = ["expr.call", "cstring.syn"]
mode = "vm-ub"
code = "E.vm.ub.call-type"
*/
#include <cstring>
using Wrong = int (*)(const char *);
int main() {
  auto bad = reinterpret_cast<Wrong>(&std::strlen);
  return bad("value"); // cf-fail
}
