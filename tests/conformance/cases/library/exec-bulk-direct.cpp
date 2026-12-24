/* cf-test
purpose = "Mutate shared result values from each iteration"
clauses = ["exec.bulk"]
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
  auto s = bulk(just(21), seq, 7, [](int i, int &n) noexcept { n += i; });
  return std::get<0>(*sync_wait(s));
}
