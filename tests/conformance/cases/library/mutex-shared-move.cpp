/* cf-test
purpose = "Moving a shared lock and releasing the shared handle preserves exactly one reader."
clauses = ["thread.lock.shared.cons", "thread.lock.shared.mod", "thread.lock.shared.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <shared_mutex>
#include <utility>
int main() {
  std::shared_mutex m;
  std::shared_lock a(m, std::defer_lock), b(m);
  if (a.owns_lock() || a.mutex() != b.mutex())
    return 1;
  a = std::move(b);
  if (!a || b.mutex() || b.owns_lock())
    return 2;
  auto p = a.release();
  if (a.mutex() || p != &m)
    return 3;
  {
    std::shared_lock adopt(m, std::adopt_lock);
  }
  if (!m.try_lock())
    return 4;
  m.unlock();
  return 42;
}
