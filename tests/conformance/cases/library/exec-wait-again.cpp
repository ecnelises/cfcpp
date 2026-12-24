/* cf-test
purpose = "Wait on the same copyable sender twice"
clauses = ["exec.sync.wait"]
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
  int a = 0;
  auto y = just(21);
  for (int i = 0; i < 2; ++i) {
    auto x = sync_wait(y);
    a += std::get<0>(*x);
  }
  return a;
}
