/* cf-test
purpose = "Distinguish an unassociated unique lock from a repeat attempt on an owned lock."
clauses = ["thread.lock.unique.locking", "thread.mutex.class"]
mode = "run"
result = 42
hosted = true
*/
#include <mutex>
#include <system_error>
#include <thread>
constinit std::mutex m;
static_assert(std::is_standard_layout_v<std::mutex>);
static_assert(std::is_nothrow_default_constructible_v<std::mutex>);
int main() {
  std::unique_lock<std::mutex> empty;
  int n = 0;
  try {
    empty.lock();
  } catch (std::system_error &e) {
    if (e.code() == std::errc::operation_not_permitted)
      n = 22;
  }
  {
    std::unique_lock hold(m);
    try {
      hold.try_lock();
    } catch (std::system_error &e) {
      if (e.code() == std::errc::resource_deadlock_would_occur)
        n += 20;
    }
  }
  return n;
}
