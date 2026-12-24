/* cf-test
purpose = "Run a recursive chain of task operations"
clauses = ["task.state", "task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
task<int> g(int n) {
  if (!n)
    co_return 0;
  int x = co_await g(n - 1);
  co_return x + 7;
}
task<int> f() { co_return co_await g(6); }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
