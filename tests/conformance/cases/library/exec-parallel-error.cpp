/* cf-test
purpose = "Forward a scheduling exception from a replacement"
clauses = ["exec.parschedrepl.psb"]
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
  Backend::mode = 1;
  try {
    sync_wait(schedule(get_parallel_scheduler()));
  } catch (int n) {
    return n;
  }
  return 1;
}
