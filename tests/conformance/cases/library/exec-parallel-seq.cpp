/* cf-test
purpose = "Run a sequenced loop over a saved datum"
clauses = ["exec.par.scheduler", "exec.bulk"]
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
  auto s = schedule(get_parallel_scheduler()) | then([] { return 21; }) |
           bulk(seq, 7, [](int i, int &n) { n += i; });
  return std::get<0>(*sync_wait(s));
}
