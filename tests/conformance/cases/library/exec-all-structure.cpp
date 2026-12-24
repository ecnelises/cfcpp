/* cf-test
purpose = "Decompose a join into the tag, data and child senders"
clauses = ["exec.when.all", "exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto [tag, data, a, b] = when_all(just(40), just(2));
  auto [x, y] = *std::this_thread::sync_wait(when_all(a, b));
  return x + y;
}
