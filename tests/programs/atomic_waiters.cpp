#include <atomic>
#include <thread>

int exchange_rounds(bool batch) {
  // The 128 KiB stride preserves the low bits used by the wait queues.
  // Waking the wrong element would leave the producer waiting forever.
  constexpr int stride = 1 << 17;
  constexpr int workers = 4;
  constexpr int rounds = 128;
  auto *storage = new unsigned char[workers * stride];
  std::thread threads[workers];
  for (int n = 0; n < workers; ++n) {
    storage[n * stride] = 0;
    threads[n] = std::thread([=] {
      std::atomic_ref<unsigned char> value(storage[n * stride]);
      for (int i = 0; i < rounds; ++i) {
        value.wait(2 * i);
        value.store(2 * i + 2);
        value.notify_one();
      }
    });
  }
  for (int i = 0; i < rounds; ++i) {
    for (int k = 0; k < workers; ++k) {
      int n = (k + i) % workers;
      std::atomic_ref<unsigned char> value(storage[n * stride]);
      value.store(2 * i + 1);
      value.notify_one();
      if (!batch)
        value.wait(2 * i + 1);
    }
    // In the second pass, release all four workers before waiting for
    // acknowledgements. They register and signal on one queue at once.
    if (batch)
      for (int n = 0; n < workers; ++n) {
        std::atomic_ref<unsigned char> value(storage[n * stride]);
        value.wait(2 * i + 1);
      }
  }
  for (auto &t : threads)
    t.join();
  int result = 0;
  for (int n = 0; n < workers; ++n)
    result += storage[n * stride];
  delete[] storage;
  return result;
}

int main() {
  if (exchange_rounds(false))
    return 1;
  return exchange_rounds(true) ? 2 : 0;
}
