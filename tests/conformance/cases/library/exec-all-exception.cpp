/* cf-test
purpose = "Propagate a throwing child continuation"
clauses = ["exec.when.all", "exec.then"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
int main() {
  auto s = when_all(just(2), just() | then([]() -> int { throw 42; }));
  try {
    std::this_thread::sync_wait(std::move(s));
  } catch (int n) {
    return n;
  }
  return 0;
}
