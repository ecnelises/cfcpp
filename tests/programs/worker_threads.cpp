#include <atomic>
#include <thread>

// Force every worker to overlap its peers and publish a result through
// thread-local destruction before the joining thread inspects it.
namespace {
constexpr int count = 8;
std::atomic<int> ready, done;
std::atomic<bool> start;

struct Record {
  int *slot = nullptr;
  int value = 0;
  ~Record() {
    *slot = value;
    ++done;
  }
};
thread_local Record record;

struct Work {
  int *slots;
  void operator()(int n, std::thread::id *ids) && {
    ids[n] = std::this_thread::get_id();
    record.slot = slots + n;
    record.value = 1 + n;
    ++ready;
    while (!start.load())
      std::this_thread::yield();
    for (int i = 0; i < 512; ++i) {
      record.value = (record.value * 31 + n) % 32767;
      if (i % 64 == 0)
        std::this_thread::yield();
    }
  }
};
} // namespace

int main() {
  for (int repeat = 0; repeat < 8; ++repeat) {
    ready = done = 0;
    start = false;
    int slots[count] = {};
    std::thread::id observed[count], ids[count];
    std::thread threads[count];
    for (int i = 0; i < count; ++i) {
      threads[i] = std::thread(Work{slots}, i, observed);
      ids[i] = threads[i].get_id();
    }
    while (ready.load() != count)
      std::this_thread::yield();
    start = true;
    for (int i = count - 1; i >= 0; --i)
      threads[i].join();
    if (done.load() != count)
      return 1;
    for (int i = 0; i < count; ++i) {
      if (ids[i] != observed[i] || ids[i] == std::this_thread::get_id())
        return 2;
      for (int j = 0; j < i; ++j)
        if (ids[i] == ids[j])
          return 3;
      int value = i + 1;
      for (int step = 0; step < 512; ++step)
        value = (value * 31 + i) % 32767;
      if (slots[i] != value)
        return 4;
    }
  }
}
