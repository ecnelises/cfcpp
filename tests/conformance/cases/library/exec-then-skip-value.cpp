/* cf-test
purpose = "Forward values through error and stopped handlers"
clauses = ["exec.then"]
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
  auto r = sync_wait(just(42) | upon_stopped([]() { return 0; }) |
                     upon_error([](int) { return 0; }));
  return std::get<0>(*r);
}
