/* cf-test
purpose = "Reject wraparound of skip plus maximum depth before skipping any entries."
clauses = ["stacktrace.basic.cons"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
*/
#include <stacktrace>
int main() {
  auto t = std::stacktrace::current(1, std::size_t(-1)); // cf-fail
  return t.size();
}
