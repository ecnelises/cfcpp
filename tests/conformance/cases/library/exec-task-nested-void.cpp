/* cf-test
purpose = "Await a task without a value result"
clauses = ["task.promise"]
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
task<> g(int &n) {
  n = 42;
  co_return;
}
task<int> f() {
  int n = 0;
  co_await g(n);
  co_return n;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
