#include <atomic>
#include <barrier>
#include <thread>
#include <utility>

namespace {
constexpr int rounds = 64;
constexpr int workers = 6;
std::barrier<> start(workers);
std::atomic<int> errors, tries[rounds], failures[rounds];

struct Record {
  int index;
  int values[16];
  explicit Record(int n) : index(n) {
    int attempt = ++tries[n];
    for (int i = 0; i < 16; ++i) {
      values[i] = n * 17 + i;
      if (i == 7) {
        std::this_thread::yield();
        if (attempt <= n % 3)
          throw n;
      }
    }
  }
  ~Record() { index = -1; }
};

// Each specialization forces a fresh guard. Some initializations have
// to fail once or twice before another caller can publish the object.
template <int N> Record &get() {
  static Record record(N);
  return record;
}
Record *addresses[workers][rounds];

template <int N> void check(int id) {
  start.arrive_and_wait();
  for (;;) {
    try {
      auto &r = get<N>();
      addresses[id][N] = &r;
      if (r.index != N)
        ++errors;
      for (int i = 0; i < 16; ++i)
        if (r.values[i] != N * 17 + i)
          ++errors;
      for (int i = 0; i < 64; ++i)
        if (&get<N>() != &r)
          ++errors;
      return;
    } catch (int n) {
      if (n != N)
        ++errors;
      ++failures[N];
    }
  }
}
template <int... N> void run(int id, std::integer_sequence<int, N...>) {
  (check<N>(id), ...);
}
void work(int id) { run(id, std::make_integer_sequence<int, rounds>{}); }
} // namespace

int main() {
  std::thread threads[workers];
  for (int i = 0; i < workers; ++i)
    threads[i] = std::thread(work, i);
  for (auto &t : threads)
    t.join();
  if (errors.load())
    return 1;
  for (int i = 0; i < rounds; ++i) {
    if (tries[i].load() != i % 3 + 1 || failures[i].load() != i % 3)
      return 2;
    for (int w = 1; w < workers; ++w)
      if (addresses[w][i] != addresses[0][i])
        return 3;
  }
}
