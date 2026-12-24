#include <atomic>
#include <memory>
#include <thread>

std::atomic<int> created;
std::atomic<int> destroyed;
std::atomic<bool> torn;
std::atomic<bool> ready;

struct Snapshot {
  unsigned value;
  unsigned check;
  Snapshot(unsigned n) : value(n), check(~n) { ++created; }
  ~Snapshot() { ++destroyed; }
  void verify() const {
    if (check != ~value)
      torn.store(true);
  }
};

using Strong = std::shared_ptr<Snapshot>;
using Weak = std::weak_ptr<Snapshot>;
std::atomic<Strong> cell;
std::atomic<Weak> observer;

void update() {
  ready.wait(false);
  for (int i = 0; i < 2048; ++i) {
    Strong old = cell.load();
    for (;;) {
      old->verify();
      auto next = std::make_shared<Snapshot>(old->value + 1);
      if (cell.compare_exchange_weak(old, next, std::memory_order_release)) {
        observer.exchange(next);
        break;
      }
    }
    Strong current = observer.load().lock();
    if (current)
      current->verify();
  }
}

int main() {
  cell = std::make_shared<Snapshot>(0);
  std::thread workers[4];
  for (auto &worker : workers)
    worker = std::thread(update);
  ready.store(true);
  ready.notify_all();
  for (auto &worker : workers)
    worker.join();
  if (cell.load()->value != 8192 || torn.load())
    return 1;
  cell.store(nullptr);
  if (!observer.exchange(Weak{}).expired())
    return 2;
  return created.load() >= 8193 && created.load() == destroyed.load() ? 0 : 3;
}
