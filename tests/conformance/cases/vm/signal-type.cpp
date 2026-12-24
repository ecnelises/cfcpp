/* cf-test
purpose = "Check the signature of a function registered as a signal handler."
clauses = ["csignal.syn", "support.signal", "expr.call"]
mode = "vm-ub"
code = "E.vm.ub.call-type"
*/
#include <csignal>
int other(int n) { return n; }
int main() {
  auto handler = reinterpret_cast<void (*)(int)>(&other);
  std::signal(SIGTERM, handler); // cf-fail
}
