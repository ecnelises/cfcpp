/* cf-test
purpose = "Expose signal types and callable addresses globally through the C++ wrapper alone."
clauses = ["csignal.syn", "support.signal", "headers"]
mode = "run"
result = 42
hosted = true
profile = "global-c-names"
*/
#include <csignal>
volatile sig_atomic_t delivered;
extern "C" void receive(int value) { delivered = value; }
int main() {
  auto install = &::signal;
  auto send = &::raise;
  auto previous = install(SIGTERM, receive);
  if (previous == SIG_ERR)
    return 1;
  if (send(SIGTERM) || delivered != SIGTERM)
    return 2;
  return std::signal(SIGTERM, previous) == SIG_ERR ? 3 : 42;
}
