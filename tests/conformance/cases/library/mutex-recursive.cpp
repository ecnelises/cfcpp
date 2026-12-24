/* cf-test
purpose = "An intermediate recursive unlock keeps the mutex closed to other threads."
clauses = ["thread.mutex.recursive", "thread.lock.guard"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <thread>
int main() {
  std::recursive_mutex m;
  m.lock();
  {
    std::lock_guard first(m);
    if (!m.try_lock())
      return 1;
    m.unlock();
  }
  int n = 42;
  std::thread a([&] {
    if (m.try_lock()) {
      m.unlock();
      n = 2;
    }
  });
  a.join();
  m.unlock();
  if (!m.try_lock())
    return 3;
  m.unlock();
  return n;
}
