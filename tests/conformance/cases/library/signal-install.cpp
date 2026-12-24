/* cf-test
purpose = "Install and restore handlers and observe the signal number through a volatile sig_atomic_t."
clauses = ["csignal.syn", "support.signal"]
mode = "run"
result = 42
hosted = true
*/
#include <csignal>
#include <type_traits>
static_assert(std::is_integral_v<std::sig_atomic_t>);
static_assert(SIGINT > 0 && SIGFPE > 0 && SIGILL > 0 && SIGSEGV > 0 &&
              SIGTERM > 0 && SIGABRT > 0);
volatile std::sig_atomic_t seen;
extern "C" void first(int sig) { seen = sig; }
extern "C" void second(int sig) { seen = 2 * sig; }
int main() {
  if (SIG_DFL == SIG_IGN || SIG_DFL == SIG_ERR || SIG_IGN == SIG_ERR)
    return 1;
  auto previous = std::signal(SIGTERM, first);
  if (previous == SIG_ERR)
    return 2;
  if (std::signal(SIGTERM, second) != first)
    return 3;
  if (std::raise(SIGTERM) || seen != 2 * SIGTERM)
    return 4;
  if (std::signal(SIGTERM, SIG_IGN) == SIG_ERR || std::raise(SIGTERM))
    return 5;
  if (seen != 2 * SIGTERM || std::signal(SIGTERM, first) != SIG_IGN)
    return 6;
  if (std::raise(SIGTERM) || seen != SIGTERM)
    return 7;
  return std::signal(SIGTERM, previous) != SIG_ERR ? 42 : 8;
}
