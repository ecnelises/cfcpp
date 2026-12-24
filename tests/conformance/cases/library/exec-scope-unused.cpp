/* cf-test
purpose = "Join an unused scope immediately"
clauses = ["exec.simple.counting.mem"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  simple_counting_scope s;
  auto r = sync_wait(s.join());
  return r ? 42 : 0;
}
