/* cf-test
purpose = "Return a move-only result through a nested task"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <memory>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<std::unique_ptr<int>> g() { co_return std::make_unique<int>(42); }
task<int> f() {
  auto p = co_await g();
  co_return *p;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
