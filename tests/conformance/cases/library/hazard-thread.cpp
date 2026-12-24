/* cf-test
purpose = "Keep the removed object alive across a concurrent retire until the reader leaves."
clauses = ["saferecl.hp.general", "saferecl.hp.base", "saferecl.hp.holder.mem"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hazard_pointer>
#include <thread>
struct Obj : std::hazard_pointer_obj_base<Obj> {
  std::atomic<int> *disposed;
  int value;
  Obj(std::atomic<int> *d, int x) : disposed(d), value(x) {}
  ~Obj() { disposed->store(value); }
};
int main() {
  static std::atomic<int> n(0);
  std::atomic<Obj *> a(new Obj(&n, 42));
  int value = 0;
  std::atomic<int> phase(0);
  std::thread t([&] {
    auto h = std::make_hazard_pointer();
    auto p = h.protect(a);
    phase.store(1);
    phase.notify_one();
    phase.wait(1);
    value = n.load() == 0 ? p->value : 1;
  });
  phase.wait(0);
  a.exchange(nullptr)->retire();
  phase.store(2);
  phase.notify_one();
  t.join();
  return value;
}
