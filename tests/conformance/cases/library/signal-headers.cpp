/* cf-test
purpose = "Call both functions through their addresses and share installations across the two header spellings."
clauses = ["csignal.syn", "support.signal", "headers"]
mode = "run"
result = 42
hosted = true
*/
#include <csignal>
#include <signal.h>
volatile sig_atomic_t received;
extern "C" void receive(int n) { received = n; }
int main() {
  using Handler = void (*)(int);
  Handler (*install)(int, Handler) = &signal;
  int (*send)(int) = &std::raise;
  if (install(SIGTERM, receive) == SIG_ERR)
    return 1;
  if (std::signal(SIGINT, SIG_IGN) == SIG_ERR)
    return 2;
  if (raise(SIGINT) || received != 0)
    return 3;
  if (send(SIGTERM) || received != SIGTERM)
    return 4;
  return install(SIGINT, SIG_DFL) == SIG_IGN ? 42 : 5;
}
