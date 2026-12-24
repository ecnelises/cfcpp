/* cf-test
purpose = "Start the child through the waiting scheduler"
clauses = ["exec.starts.on", "exec.sync.wait"]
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
           let_value([](auto &sch) { return starts_on(sch, just(42)); });
  return std::get<0>(*sync_wait(s));
}
