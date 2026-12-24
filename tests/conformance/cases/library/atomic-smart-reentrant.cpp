/* cf-test
purpose = "Allow a displaced deleter to load and replace the value that just displaced it."
clauses = ["util.smartptr.atomic.shared"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
  using P = std::shared_ptr<int>;
  std::atomic<P> cell;
  cell = P(new int(19), [&](int *p) {
    cell.store(std::make_shared<int>(*p + *cell.load()));
    delete p;
  });
  cell.store(std::make_shared<int>(23));
  return *cell.load();
}
