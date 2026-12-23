/* cf-test
purpose = "Detect self join on a fully constructed thread without losing the handle."
clauses = ["thread.thread.member", "thread.thread.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <atomic>
#include <system_error>
int main() {
  std::atomic<bool> done(false);
  int result = 1;
  std::thread t([&] {
    try {
      t.join();
    } catch (const std::system_error &e) {
      if (e.code() == std::errc::resource_deadlock_would_occur)
        result = 42;
    }
    done.store(true);
  });
  while (!done.load())
    std::this_thread::yield();
  t.join();
  return result;
}
