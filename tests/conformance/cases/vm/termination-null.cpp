/* cf-test
purpose = "Reject registration of a null termination handler in the checked VM."
clauses = ["support.start.term", "res.on.arguments"]
mode = "vm-ub"
code = "E.vm.ub.function-pointer"
*/
#include <cstdlib>
int main() {
  return std::atexit(nullptr); // cf-fail
}
