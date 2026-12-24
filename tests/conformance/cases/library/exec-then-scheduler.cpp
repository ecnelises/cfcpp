/* cf-test
purpose = "Forward the scheduler query through an adaptor"
clauses = ["exec.then", "exec.read.env"]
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
           then([](auto sch) { return scheduler<decltype(sch)> ? 42 : 0; });
  return std::get<0>(*sync_wait(s));
}
