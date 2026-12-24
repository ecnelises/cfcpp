/* cf-test
purpose = "Retain child values across a bulk request"
clauses = ["exec.par.scheduler", "exec.bulk"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "parallel_backend.hpp"
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = schedule(get_parallel_scheduler()) | then([] { return 21; }) |
           bulk_unchunked(par, 7, [](int i, int &n) { n += i; });
  auto r = sync_wait(std::move(s));
  return std::get<0>(*r);
}
