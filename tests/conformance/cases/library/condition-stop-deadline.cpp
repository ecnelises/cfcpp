/* cf-test
purpose = "Evaluate the interruptible predicate again after a timeout."
clauses = ["thread.condition.condvarany", "thread.condvarany.intwait"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <condition_variable>
#include <thread>
int main() {
  std::condition_variable_any cv;
  std::mutex m;
  std::unique_lock lock(m);
  std::stop_source request;
  int counter = 0;
  auto ok =
      cv.wait_until(lock, request.get_token(), std::chrono::steady_clock::now(),
                    [&] { return ++counter > 1; });
  return ok && counter == 2 && lock.owns_lock() ? 42 : 1;
}
