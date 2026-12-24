/* cf-test
purpose = "Rethrow an exception raised by one chunk"
clauses = ["exec.par.scheduler", "exec.bulk"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include "parallel_backend.hpp"
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = schedule(get_parallel_scheduler()) |
           bulk_chunked(par, 5, [](int b, int e) {
             if (b)
               throw 42;
           });
  try {
    sync_wait(s);
  } catch (int n) {
    return n;
  }
  return 1;
}
