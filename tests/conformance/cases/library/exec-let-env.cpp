/* cf-test
purpose = "Derive a start scheduler from the first completion"
clauses = ["exec.let", "exec.get.start.scheduler"]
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
  auto s = just(42) | let_value([](int &n) {
             return read_env(get_start_scheduler) | then([&n](auto sch) {
                      return scheduler<decltype(sch)> ? n : 0;
                    });
           });
  return std::get<0>(*sync_wait(std::move(s)));
}
