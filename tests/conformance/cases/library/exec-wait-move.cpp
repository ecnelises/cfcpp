/* cf-test
purpose = "Transfer move-only objects into the waiting result"
clauses = ["exec.sync.wait"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <memory>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() {
  auto r = sync_wait(just(std::make_unique<int>(42)));
  return *std::get<0>(*r);
}
