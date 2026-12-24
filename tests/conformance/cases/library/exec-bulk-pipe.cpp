/* cf-test
purpose = "Bind the execution policy and iteration count in a closure"
clauses = ["exec.bulk", "exec.adapt.obj"]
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
  auto s = just(21) | bulk(seq, 7, [](int i, int &n) noexcept { n += i; });
  return std::get<0>(*sync_wait(std::move(s)));
}
