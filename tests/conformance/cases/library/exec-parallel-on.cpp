/* cf-test
purpose = "Switch to the pool and return to the waiting context"
clauses = ["exec.par.scheduler", "exec.on"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <thread>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = get_parallel_scheduler();
  auto main = std::this_thread::get_id();
  int n = 0;
  auto f = on(s, just(6) | then([&](int x) {
                   n = std::this_thread::get_id() != main ? x * 7 : 0;
                 }));
  sync_wait(f);
  return n;
}
