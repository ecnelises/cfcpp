/* cf-test
purpose = "Run nested operations with separate saved arguments"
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
  auto s = just(41) | let_value([](int &n) {
             return just(n) | let_value([](int &x) { return just(x + 1); });
           });
  return std::get<0>(*sync_wait(std::move(s)));
}
