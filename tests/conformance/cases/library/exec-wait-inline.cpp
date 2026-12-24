/* cf-test
purpose = "Wait for the empty tuple of an inline completion"
clauses = ["exec.sync.wait", "exec.inline.scheduler"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto r = sync_wait(schedule(inline_scheduler{}));
  return r ? 42 : 0;
}
