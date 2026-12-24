/* cf-test
purpose = "Replace a stopped completion with a new sender"
clauses = ["exec.let"]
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
  auto s = just_stopped() | let_stopped([]() { return just(42); });
  return std::get<0>(*sync_wait(s));
}
