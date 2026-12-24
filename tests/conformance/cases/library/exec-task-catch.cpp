/* cf-test
purpose = "Catch a nonexception error sent inside a task"
clauses = ["task.promise", "exec.as.awaitable"]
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
task<int> f() {
  try {
    co_await just_error(42);
  } catch (int n) {
    co_return n;
  }
  co_return 1;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
