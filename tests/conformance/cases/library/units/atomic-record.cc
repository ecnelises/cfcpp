#include <atomic>
struct State {
  unsigned seq, a, b;
};
void record_worker(State *p) {
  std::atomic_ref<State> ref(*p);
  for (int i = 0; i < 20; ++i) {
    auto old = ref.load();
    while (!ref.compare_exchange_strong(old, {old.seq + 1, old.a, old.b + 1})) {
    }
  }
  ref.notify_one();
}
