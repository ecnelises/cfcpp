/* cf-test
purpose = "Preserve the order of multiple result values"
clauses = ["exec.sync.wait"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto [a, b] = *sync_wait(just(19, 23));
  return a + b;
}
