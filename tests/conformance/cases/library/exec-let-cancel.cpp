/* cf-test
purpose = "Continue from a stopped inner sender"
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
  auto s = just(42) | let_value([](int &x) { return just_stopped(); }) |
           let_stopped([]() { return just(42); });
  return std::get<0>(*sync_wait(std::move(s)));
}
