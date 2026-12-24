/* cf-test
purpose = "Flatten empty and multi-value completions"
clauses = ["exec.when.all"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto [a, b, c] = *sync_wait(when_all(just(19, 22), just(), just(1)));
  return a + b + c;
}
