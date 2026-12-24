/* cf-test
purpose = "Launch the next sender without arguments"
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
  auto s = just() | let_value([]() { return just(42); });
  return std::get<0>(*sync_wait(std::move(s)));
}
