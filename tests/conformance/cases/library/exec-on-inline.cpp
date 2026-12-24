/* cf-test
purpose = "Return to the waiting loop after inline execution"
clauses = ["exec.on"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = on(inline_scheduler{}, just(42));
  return std::get<0>(*sync_wait(std::move(s)));
}
