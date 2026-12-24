/* cf-test
purpose = "Permit immediate termination from a handler installed for abort."
clauses = ["csignal.syn", "support.signal", "support.start.term"]
mode = "run"
result = 42
hosted = true
*/
#include <csignal>
#include <cstdlib>
extern "C" void stop(int sig) { std::_Exit(sig == SIGABRT ? 42 : 1); }
int main() {
  if (std::signal(SIGABRT, stop) == SIG_ERR)
    return 2;
  std::abort();
}
