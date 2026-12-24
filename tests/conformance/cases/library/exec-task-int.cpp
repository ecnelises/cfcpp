/* cf-test
purpose = "Return a single datum through sync_wait"
clauses = ["task.overview", "task.members"]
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
task<int> f() { co_return 42; }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
