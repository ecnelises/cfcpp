/* cf-test
purpose = "Deliver a value through the pool"
clauses = ["exec.par.scheduler", "exec.continues.on"]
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
int main() {
  auto a = get_parallel_scheduler();
  auto f = continues_on(just(6), a) | then([](int n) { return n * 7; });
  return std::get<0>(*sync_wait(f));
}
