/* cf-test
purpose = "Deliver multiple values in child order"
clauses = ["exec.when.all"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = when_all(just(40), just(2));
  auto [a, b] = *sync_wait(std::move(s));
  return a + b;
}
