/* cf-test
purpose = "Start the next operation on the scheduler from the waiting environment"
clauses = ["exec.let", "exec.schedule"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = read_env(get_scheduler) | let_value([](auto &sch) {
             return schedule(sch) | then([]() { return 42; });
           });
  return std::get<0>(*sync_wait(std::move(s)));
}
