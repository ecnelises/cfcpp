/* cf-test
purpose = "Transfer completion to the waiting scheduler"
clauses = ["exec.continues.on", "exec.sync.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = read_env(get_scheduler) |
           let_value([](auto &sch) { return continues_on(just(42), sch); });
  return std::get<0>(*sync_wait(s));
}
