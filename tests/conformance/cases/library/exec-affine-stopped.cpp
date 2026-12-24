/* cf-test
purpose = "Preserve stopped completion on the starting scheduler"
clauses = ["exec.affine"]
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
  auto s = affine(just_stopped()) | upon_stopped([] { return 42; });
  return std::get<0>(*sync_wait(s));
}
