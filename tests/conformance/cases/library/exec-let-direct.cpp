/* cf-test
purpose = "Invoke a continuation returning a sender"
clauses = ["exec.let"]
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
  auto s = let_value(just(40), [](int &x) noexcept { return just(x + 2); });
  auto a = sync_wait(std::move(s));
  return std::get<0>(*a);
}
