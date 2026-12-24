/* cf-test
purpose = "Start an inline child operation on the inline scheduler"
clauses = ["exec.starts.on", "exec.inline.scheduler"]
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
  auto s = starts_on(inline_scheduler{}, just(42));
  return std::get<0>(*sync_wait(std::move(s)));
}
