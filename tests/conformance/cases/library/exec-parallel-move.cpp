/* cf-test
purpose = "Retain a move-only datum for each chunk"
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
  auto s = schedule(get_parallel_scheduler()) |
           then([] { return std::make_unique<int>(35); }) |
           bulk_chunked(par, 7, [](int b, int e, std::unique_ptr<int> &p) {
             *p += e - b;
           });
  auto r = sync_wait(std::move(s));
  return *std::get<0>(*r);
}
