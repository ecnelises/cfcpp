/* cf-test
purpose = "Deduce scoped locks for zero, one or multiple objects and adopt an already locked pack."
clauses = ["thread.lock.scoped", "thread.lock.algorithm"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
int main() {
  std::mutex m, n;
  std::recursive_mutex p;
  {
    std::scoped_lock x(m, n, p);
  }
  {
    std::scoped_lock y(m);
    static_assert(std::is_same_v<decltype(y)::mutex_type, std::mutex>);
  }
  {
    std::scoped_lock z;
  }
  if (std::try_lock(m, n, p) != -1)
    return 1;
  {
    std::scoped_lock g(std::adopt_lock, m, n, p);
  }
  if (!m.try_lock())
    return 2;
  m.unlock();
  return 42;
}
