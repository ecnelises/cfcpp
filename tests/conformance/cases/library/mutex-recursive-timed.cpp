/* cf-test
purpose = "Recursive timed ownership counts nested acquisitions and release transfers the final unlock."
clauses = ["thread.timedmutex.recursive", "thread.lock.unique.mod"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
int main() {
  std::recursive_timed_mutex m;
  std::unique_lock x(m);
  std::unique_lock y(m, std::chrono::milliseconds(1));
  if (!y)
    return 1;
  y.unlock();
  auto *p = x.release();
  if (!p || x.mutex())
    return 2;
  p->unlock();
  return 42;
}
