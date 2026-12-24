#include <atomic>
#include <latch>
#include <mutex>
#include <shared_mutex>
#include <thread>

namespace {
constexpr int workers = 4;
constexpr int rounds = 1024;

int once() {
  std::once_flag flag;
  std::latch start(workers);
  int attempts = 0, payload = 0;
  std::atomic<int> caught(0), errors(0);
  auto initialize = [&] {
    int current = ++attempts;
    std::this_thread::yield();
    if (current <= 3)
      throw current;
    payload = 42;
  };
  std::thread jobs[workers];
  for (auto &job : jobs)
    job = std::thread([&] {
      start.arrive_and_wait();
      for (;;) {
        try {
          std::call_once(flag, initialize);
          if (payload != 42 || attempts != 4)
            ++errors;
          return;
        } catch (int n) {
          caught += n;
        }
      }
    });
  for (auto &job : jobs)
    job.join();
  return errors.load() || caught.load() != 6 || attempts != 4 ? 1 : 0;
}

int opposing_orders() {
  std::mutex a;
  std::recursive_mutex b;
  std::timed_mutex c;
  int updates = 0;
  std::latch start(workers);
  std::thread jobs[workers];
  for (int n = 0; n < workers; ++n)
    jobs[n] = std::thread([&, n] {
      start.arrive_and_wait();
      for (int i = 0; i < rounds; ++i)
        if ((i + n) % 2) {
          std::scoped_lock held(a, b, c);
          std::lock_guard again(b);
          ++updates;
        } else {
          std::unique_lock first(c, std::defer_lock);
          std::unique_lock second(b, std::defer_lock);
          std::unique_lock third(a, std::defer_lock);
          std::lock(first, second, third);
          ++updates;
        }
    });
  for (auto &job : jobs)
    job.join();
  return updates == workers * rounds ? 0 : 2;
}

int snapshots() {
  std::shared_timed_mutex m;
  int value = 0, copy = 0;
  std::atomic<int> errors(0);
  std::latch start(workers);
  std::thread jobs[workers];
  for (int n = 0; n < workers; ++n)
    jobs[n] = std::thread([&, n] {
      start.arrive_and_wait();
      for (int i = 0; i < rounds; ++i) {
        if (n % 2) {
          std::unique_lock held(m);
          ++value;
          std::this_thread::yield();
          copy = value;
        } else {
          std::shared_lock held(m);
          int snapshot = value;
          std::this_thread::yield();
          if (snapshot != copy)
            ++errors;
        }
      }
    });
  for (auto &job : jobs)
    job.join();
  return errors.load() || copy != workers / 2 * rounds ? 4 : 0;
}
} // namespace

int main() { return once() + opposing_orders() + snapshots(); }
