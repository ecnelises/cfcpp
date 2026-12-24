/* cf-test
purpose = "Deliver a saved value through an inline schedule"
clauses = ["exec.continues.on", "exec.inline.scheduler"]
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
  auto s = continues_on(just(42), inline_scheduler{});
  return std::get<0>(*sync_wait(std::move(s)));
}
