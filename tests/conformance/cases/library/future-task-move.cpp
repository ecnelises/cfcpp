/* cf-test
purpose = "Reset a move-only target that consumes an argument and requires an lvalue receiver."
clauses = ["futures.task", "futures.task.members"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <memory>
struct Target {
  std::unique_ptr<int> n;
  explicit Target(int v) : n(std::make_unique<int>(v)) {}
  int operator()(std::unique_ptr<int> x) & { return ++*n + *x; }
};
int main() {
  std::packaged_task<int(std::unique_ptr<int>)> t(Target(19));
  auto a = t.get_future();
  t(std::make_unique<int>(22));
  t.reset();
  t(std::make_unique<int>(21));
  return a.get() == 42 ? t.get_future().get() : 0;
}
