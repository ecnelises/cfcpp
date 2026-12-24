/* cf-test
purpose = "Bind a scheduler and closure in a pipeline"
clauses = ["exec.on", "exec.adapt.obj"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto s = just(40) |
           on(inline_scheduler{}, then([](int i) noexcept { return i + 2; }));
  return std::get<0>(*sync_wait(s));
}
