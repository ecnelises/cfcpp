/* cf-test
purpose = "Deliver a process-wide handler on a worker thread and update a lock-free atomic."
clauses = ["csignal.syn", "support.signal", "atomics.types.generic", "thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <atomic>
#include <csignal>
#include <thread>
std::atomic<int> total{0};
static_assert(std::atomic<int>::is_always_lock_free);
extern "C" void handler(int n) {
  if (n == SIGTERM)
    total.fetch_add(21, std::memory_order_relaxed);
  std::signal(n, handler);
}
int main() {
  if (std::signal(SIGTERM, handler) == SIG_ERR)
    return 1;
  int rc = 0;
  std::thread worker([&] { rc = std::raise(SIGTERM); });
  worker.join();
  if (rc || total.load() != 21)
    return 2;
  if (std::raise(SIGTERM))
    return 3;
  return total.load();
}
