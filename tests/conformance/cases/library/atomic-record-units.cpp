/* cf-test
purpose = "Serialize independent atomic references across translation units."
clauses = ["atomics.ref.ops", "atomics.wait", "dcl.inline"]
mode = "run"
result = 42
hosted = true
units = ["units/atomic-record.cc"]
*/
#include <atomic>
#include <thread>
struct State {
  unsigned seq, a, b;
};
void record_worker(State *);
int main() {
  State v{2, 0, 0};
  std::atomic_ref<State> ref(v);
  std::thread worker(record_worker, &v);
  for (int i = 0; i < 20; ++i) {
    auto old = ref.load();
    while (!ref.compare_exchange_strong(old, {old.seq + 1, old.a + 1, old.b})) {
    }
  }
  auto snapshot = ref.load();
  if (snapshot.b == 0)
    ref.wait(snapshot);
  worker.join();
  auto result = ref.load();
  return result.a == 20 && result.b == 20 ? result.seq : 1;
}
