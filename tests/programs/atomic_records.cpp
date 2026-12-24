#include <atomic>
#include <thread>

struct Ledger {
  unsigned long long total;
  unsigned counts[4];
  unsigned check;

  bool valid() const {
    return total == counts[0] + counts[1] + counts[2] + counts[3] &&
           check == (counts[0] ^ counts[1] ^ counts[2] ^ counts[3]);
  }
};

std::atomic<Ledger> published;
Ledger shared;
std::atomic<bool> ready;
std::atomic<bool> torn;

void worker(int index) {
  std::atomic_ref<Ledger> ref(shared);
  ready.wait(false);
  for (int i = 0; i < 4096; ++i) {
    Ledger old = ref.load(std::memory_order_relaxed);
    Ledger next;
    do {
      if (!old.valid()) {
        torn.store(true);
        return;
      }
      next = old;
      ++next.total;
      next.check ^= next.counts[index];
      ++next.counts[index];
      next.check ^= next.counts[index];
    } while (!ref.compare_exchange_weak(old, next));
    if (!published.exchange(next).valid() || !published.load().valid())
      torn.store(true);
  }
}

int main() {
  std::thread jobs[4];
  for (int i = 0; i < 4; ++i)
    jobs[i] = std::thread(worker, i);
  ready.store(true);
  ready.notify_all();
  for (auto &j : jobs)
    j.join();
  if (torn.load() || !shared.valid() || shared.total != 16384)
    return 1;
  for (auto n : shared.counts)
    if (n != 4096)
      return 2;
  return 0;
}
