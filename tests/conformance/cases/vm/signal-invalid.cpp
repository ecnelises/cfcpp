/* cf-test
purpose = "Diagnose a handler address that is neither a function nor a valid disposition."
clauses = ["csignal.syn", "support.signal"]
mode = "vm-ub"
code = "E.vm.ub.function-pointer"
*/
#include <csignal>
int main() {
  std::signal(SIGTERM, SIG_ERR); // cf-fail
}
