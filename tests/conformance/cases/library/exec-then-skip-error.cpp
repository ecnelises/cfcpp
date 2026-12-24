/* cf-test
purpose = "Bypass a value continuation on error"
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
  auto r = sync_wait(just_error(40) | then([](int n) { return 0; }) |
                     upon_error([](int n) { return n + 2; }));
  return std::get<0>(*r);
}
