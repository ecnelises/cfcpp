/* cf-test
purpose = "Distinguish aliases with a shared owner but different stored pointers."
clauses = ["util.smartptr.atomic.shared", "util.smartptr.atomic.weak"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Pair {
  int a, b;
};
int main() {
  auto p = std::make_shared<Pair>(19, 23);
  std::shared_ptr<int> a(p, &p->a), b(p, &p->b);
  std::atomic<std::shared_ptr<int>> cell(a);
  std::atomic<std::weak_ptr<int>> watch(b);
  std::weak_ptr<int> old(a);
  if (watch.compare_exchange_strong(old, {}))
    return 1;
  if (cell.compare_exchange_strong(b, {}))
    return 2;
  return *old.lock() + *b;
}
