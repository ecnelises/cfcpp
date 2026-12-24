/* cf-test
purpose = "Compare owners even when two independent deleters refer to the same object."
clauses = ["util.smartptr.atomic.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  int n = 42;
  using P = std::shared_ptr<int>;
  P x(&n, [](int *) {}), y(&n, [](int *) {});
  std::atomic<P> cell(x);
  if (cell.compare_exchange_strong(y, nullptr))
    return 1;
  if (x.use_count() != 3 || !cell.compare_exchange_strong(y, nullptr))
    return 2;
  return *y;
}
