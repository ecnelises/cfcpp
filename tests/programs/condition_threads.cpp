#include <condition_variable>
#include <thread>

namespace {
int handoff() {
  std::condition_variable full, empty;
  std::mutex m;
  constexpr int rounds = 2048;
  int slot = -1;
  std::thread producer([&] {
    for (int i = 0; i < rounds; ++i) {
      std::unique_lock lock(m);
      empty.wait(lock, [&] { return slot < 0; });
      slot = i;
      lock.unlock();
      full.notify_one();
    }
  });
  int errors = 0;
  for (int i = 0; i < rounds; ++i) {
    std::unique_lock lock(m);
    full.wait(lock, [&] { return slot >= 0; });
    if (slot != i)
      ++errors;
    slot = -1;
    empty.notify_one();
  }
  producer.join();
  return errors ? 1 : 0;
}

int interrupt() {
  std::condition_variable_any cv;
  std::mutex m;
  bool done = false;
  std::thread threads[3];
  // Reuse the queue while stop requests race with registration and
  // notification. The other two workers can keep waiting on this key.
  for (int round = 0; round < 64; ++round) {
    std::stop_source source;
    done = false;
    int stopped = 0, ready = 0;
    for (int i = 0; i < 3; ++i)
      threads[i] = std::thread([&, i] {
        std::unique_lock lock(m);
        if (i == 0) {
          if (!cv.wait(lock, source.get_token(), [] { return false; }))
            ++stopped;
        } else {
          cv.wait(lock, [&] { return done; });
          ++ready;
        }
      });
    if (round % 2)
      source.request_stop();
    {
      std::lock_guard lock(m);
      done = true;
    }
    cv.notify_all();
    source.request_stop();
    for (auto &t : threads)
      t.join();
    if (stopped != 1 || ready != 2)
      return 2;
  }
  return 0;
}
} // namespace

int main() { return handoff() + interrupt(); }
