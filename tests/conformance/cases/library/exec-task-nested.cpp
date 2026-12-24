/* cf-test
purpose = "Await a nested task on the original scheduler"
clauses = ["task.promise", "exec.affine"]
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
task<int> g() { co_return 6; }
task<int> f() {
  auto n = co_await g();
  co_return n * 7;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
