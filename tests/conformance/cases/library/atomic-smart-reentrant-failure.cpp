/* cf-test
purpose = "Run the displaced expected deleter outside the comparison lock."
clauses = ["util.smartptr.atomic.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  using P = std::shared_ptr<int>;
  std::atomic<P> cell(std::make_shared<int>(21));
  int count = 0;
  P expected(new int(21), [&](int *p) {
    count = *cell.load();
    delete p;
  });
  if (cell.compare_exchange_strong(expected, P{}))
    return 1;
  return *expected + count;
}
