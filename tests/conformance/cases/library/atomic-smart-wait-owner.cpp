/* cf-test
purpose = "Wait until ownership changes while the stored address stays the same."
clauses = ["util.smartptr.atomic.shared", "atomics.wait"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <thread>
int main() {
  using P = std::shared_ptr<int>;
  int n = 42;
  P x(&n, [](int *) {}), y(&n, [](int *) {});
  std::atomic<P> cell(x);
  std::thread t([&] {
    cell.store(y);
    cell.notify_all();
  });
  cell.wait(x);
  auto z = cell.load();
  t.join();
  return z.owner_before(y) || y.owner_before(z) ? 1 : *z;
}
