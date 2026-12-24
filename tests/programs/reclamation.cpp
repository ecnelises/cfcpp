#include <atomic>
#include <hazard_pointer>
#include <rcu>
#include <thread>

constexpr unsigned changes = 4096;
constexpr unsigned readers = 3;
std::atomic<unsigned> reclaimed;
std::atomic<unsigned> active;
std::atomic<bool> finished;
std::atomic<bool> invalid;

struct Check {
  unsigned value, inverted;
  explicit Check(unsigned n) : value(n), inverted(~n) {}
  void verify() const {
    if (value > changes || inverted != ~value)
      invalid.store(true);
  }
  ~Check() { ++reclaimed; }
};
struct Hazard : Check, std::hazard_pointer_obj_base<Hazard> {
  explicit Hazard(unsigned n) : Check(n) {}
};
struct Version : Check, std::rcu_obj_base<Version> {
  explicit Version(unsigned n) : Check(n) {}
};

void arrived() {
  ++active;
  active.notify_one();
}

void read_hazard(std::atomic<Hazard *> *source) {
  auto slot = std::make_hazard_pointer();
  auto initial = slot.protect(*source);
  arrived();
  initial->verify();
  unsigned visits = 0;
  do {
    auto p = slot.protect(*source);
    if (!(++visits % 32))
      std::this_thread::yield();
    p->verify();
    slot.reset_protection();
  } while (!finished.load());
}

void read_version(std::atomic<Version *> *source) {
  auto &d = std::rcu_default_domain();
  d.lock();
  auto first = source->load();
  arrived();
  first->verify();
  d.unlock();
  unsigned visits = 0;
  do {
    d.lock();
    auto p = source->load();
    d.lock();
    auto next = source->load();
    d.unlock();
    if (!(++visits % 32))
      std::this_thread::yield();
    p->verify();
    next->verify();
    d.unlock();
  } while (!finished.load());
}

template <class T> bool publish(void (*read)(std::atomic<T *> *)) {
  finished.store(false);
  active.store(0);
  reclaimed.store(0);
  std::atomic<T *> source(new T(0));
  std::thread workers[readers];
  for (auto &worker : workers)
    worker = std::thread(read, &source);
  for (;;) {
    auto n = active.load();
    if (n == readers)
      break;
    active.wait(n);
  }
  for (unsigned i = 1; i <= changes; ++i) {
    source.exchange(new T(i))->retire();
    if constexpr (std::is_same_v<T, Version>) {
      if (i % 64 == 0)
        std::rcu_synchronize();
      if (i % 256 == 0)
        std::rcu_barrier();
    }
  }
  finished.store(true);
  for (auto &worker : workers)
    worker.join();
  source.exchange(nullptr)->retire();
  if constexpr (std::is_same_v<T, Version>)
    std::rcu_barrier();
  return !invalid.load() && reclaimed.load() == changes + 1;
}

int main() {
  if (!publish<Hazard>(read_hazard))
    return 1;
  if (!publish<Version>(read_version))
    return 2;
}
