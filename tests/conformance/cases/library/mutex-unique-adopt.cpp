/* cf-test
purpose = "Adopting a locked object performs no second lock operation and release skips destruction-time unlock."
clauses = ["thread.lock.unique.cons", "thread.lock.unique.mod"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
struct M {
  int count = 0;
  void lock() { ++count; }
  void unlock() { --count; }
  M *operator&() { return nullptr; }
};
int main() {
  M m;
  m.lock();
  {
    std::unique_lock g(m, std::adopt_lock);
    if (m.count != 1 || g.mutex() == nullptr || g.release() == nullptr)
      return 1;
  }
  if (m.count != 1)
    return 2;
  m.unlock();
  {
    std::unique_lock g(m, std::defer_lock);
    if (g || g.mutex() == nullptr)
      return 3;
    g.lock();
  }
  return m.count == 0 ? 42 : 4;
}
