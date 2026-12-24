/* cf-test
purpose = "Change the disposition from inside the handler and retain the new disposition for the next raise."
clauses = ["csignal.syn", "support.signal"]
mode = "run"
result = 42
hosted = true
*/
#include <csignal>
volatile std::sig_atomic_t state;
extern "C" void next(int n) {
  state = 42;
  std::signal(n, SIG_IGN);
}
extern "C" void start(int n) {
  state = 21;
  std::signal(n, next);
}
int main() {
  if (std::signal(SIGTERM, start) == SIG_ERR)
    return 1;
  if (std::raise(SIGTERM) || state != 21)
    return 2;
  if (std::raise(SIGTERM) || state != 42)
    return 3;
  if (std::raise(SIGTERM))
    return 4;
  return std::signal(SIGTERM, SIG_DFL) == SIG_IGN ? state : 5;
}
