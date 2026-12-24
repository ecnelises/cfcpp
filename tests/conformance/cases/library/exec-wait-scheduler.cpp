/* cf-test
purpose = "Read the waiting thread scheduler"
clauses = ["exec.sync.wait", "exec.get.scheduler"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  int n = 0;
  auto r = sync_wait(read_env(get_scheduler));
  return r ? 42 : n;
}
