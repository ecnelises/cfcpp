/* cf-test
purpose = "Preserve an unstoppable receiver token"
clauses = ["task.state"]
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
  auto x = co_await read_env(std::get_stop_token);
  co_return x.stop_possible() ? 1 : 42;
}
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
