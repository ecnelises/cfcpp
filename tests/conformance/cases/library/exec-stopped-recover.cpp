/* cf-test
purpose = "Recover a value from a substituted cancellation error"
clauses = ["exec.stopped.err", "exec.then"]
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
  auto s = just_stopped() | stopped_as_error(42) |
           upon_error([](int n) noexcept { return n; });
  return std::get<0>(*sync_wait(std::move(s)));
}
