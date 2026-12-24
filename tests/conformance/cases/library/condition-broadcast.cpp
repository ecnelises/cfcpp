/* cf-test
purpose = "Release one consumer and then wake both remaining consumers."
clauses = ["thread.condition.condvar"]
mode = "run"
result = 42
hosted = true
*/
#include <condition_variable>
#include <thread>
int main() {
  std::mutex m;
  std::condition_variable cv;
  std::thread jobs[3];
  int ready = 0, permit = 0, taken = 0;
  for (auto &job : jobs)
    job = std::thread([&] {
      std::unique_lock lock(m);
      ++ready;
      cv.notify_all();
      cv.wait(lock, [&] { return permit > 0; });
      --permit;
      ++taken;
      cv.notify_all();
    });
  {
    std::unique_lock lock(m);
    cv.wait(lock, [&] { return ready == 3; });
    ++permit;
    cv.notify_one();
    cv.wait(lock, [&] { return taken == 1; });
    permit = 2;
    cv.notify_all();
  }
  for (auto &job : jobs)
    job.join();
  return taken == 3 && !permit ? 42 : 1;
}
