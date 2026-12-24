/* cf-test
purpose = "Connect an immovable child operation in its final storage"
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
  auto s = just(40) | then([](int n) { return n + 1; }) |
           let_value([](int &n) { return just(n + 1); });
  return std::get<0>(*sync_wait(std::move(s)));
}
