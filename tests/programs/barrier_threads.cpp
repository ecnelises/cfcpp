#include <atomic>
#include <barrier>
#include <latch>
#include <semaphore>
#include <thread>

namespace {
int phases() {
  constexpr int workers = 4;
  constexpr int rounds = 512;
  int written[workers]{};
  int completed = 0;
  std::atomic<int> errors(0);
  std::barrier phase(workers, [&]() noexcept {
    ++completed;
    for (int n : written)
      if (n != completed)
        ++errors;
  });
  std::latch start(workers);
  std::thread jobs[workers];
  for (int n = 0; n < workers; ++n)
    jobs[n] = std::thread([&, n] {
      start.arrive_and_wait();
      for (int i = 1; i <= rounds; ++i) {
        written[n] = i;
        if ((i + n) % 2 == 0)
          phase.arrive_and_wait();
        else {
          auto token = phase.arrive();
          std::this_thread::yield();
          phase.wait(std::move(token));
        }
        if (completed != i)
          ++errors;
      }
    });
  for (auto &t : jobs)
    t.join();
  return errors.load() || completed != rounds ? 1 : 0;
}

int pipeline() {
  constexpr int capacity = 17;
  constexpr int items = 8192;
  std::counting_semaphore<capacity> free_slots(capacity), ready(0);
  int slots[capacity];
  std::thread producer([&] {
    for (int i = 0; i < items; ++i) {
      free_slots.acquire();
      slots[i % capacity] = i;
      ready.release();
    }
  });
  int errors = 0;
  for (int i = 0; i < items; ++i) {
    ready.acquire();
    if (slots[i % capacity] != i)
      ++errors;
    free_slots.release();
  }
  producer.join();
  return errors ? 2 : 0;
}
} // namespace
int main() { return phases() + pipeline(); }
