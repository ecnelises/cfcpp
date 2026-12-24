/* cf-test
purpose = "Distinguish a null stored pointer that owns a control block from an empty value."
clauses = ["util.smartptr.atomic.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  int n = 0;
  using P = std::shared_ptr<int>;
  {
    std::atomic<P> cell(nullptr);
    P empty;
    cell = P(nullptr, [&](std::nullptr_t) { n = 42; });
    if (cell.compare_exchange_strong(empty, nullptr) || empty ||
        empty.use_count() != 2)
      return 1;
    cell = nullptr;
    if (n || empty.use_count() != 1)
      return 2;
  }
  return n;
}
