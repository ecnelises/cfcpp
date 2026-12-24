/* cf-test
purpose = "Transform bulk after a scheduler transfer"
clauses = ["exec.par.scheduler", "exec.continues.on", "exec.bulk"]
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
  auto f =
      continues_on(just(6), a) | bulk(seq, 6, [](int n, int &v) { v += 6; });
  return std::get<0>(*sync_wait(f));
}
