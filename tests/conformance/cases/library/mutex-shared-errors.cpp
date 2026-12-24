/* cf-test
purpose = "A shared lock reports misuse of empty, deferred and already-owned states."
clauses = ["thread.lock.shared.locking"]
mode = "run"
result = 42
hosted = true
*/
#include <shared_mutex>
#include <system_error>
int main() {
  std::shared_lock<std::shared_mutex> empty;
  std::shared_mutex m;
  std::shared_lock x(m, std::defer_lock);
  int n = 0;
  try {
    empty.lock();
  } catch (const std::system_error &e) {
    if (e.code() == std::errc::operation_not_permitted)
      n += 10;
  }
  try {
    x.unlock();
  } catch (const std::system_error &e) {
    if (e.code() == std::errc::operation_not_permitted)
      n += 12;
  }
  x.lock();
  try {
    x.try_lock();
  } catch (const std::system_error &e) {
    if (e.code() == std::errc::resource_deadlock_would_occur)
      n += 20;
  }
  return n;
}
