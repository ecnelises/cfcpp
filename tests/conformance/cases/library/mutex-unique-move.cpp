/* cf-test
purpose = "Move assignment releases the previous mutex and leaves the source unassociated."
clauses = ["thread.lock.unique.cons", "thread.lock.unique.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <utility>
int main() {
  std::mutex m, n;
  std::unique_lock a(m), b(n);
  a = std::move(b);
  if (!a || a.mutex() != &n || b || b.mutex() != nullptr || !m.try_lock())
    return 1;
  std::lock_guard keep(m, std::adopt_lock);
  std::swap(a, b);
  return b && b.mutex() == &n && !a ? 42 : 2;
}
