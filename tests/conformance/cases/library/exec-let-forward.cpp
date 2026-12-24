/* cf-test
purpose = "Forward an error through a skipped value continuation"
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
  auto s = just_error(40) | let_value([](int &) { return just(0); }) |
           let_error([](int &x) { return just(x + 2); });
  return std::get<0>(*sync_wait(std::move(s)));
}
