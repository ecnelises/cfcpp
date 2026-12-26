/* cf-test
purpose = "Recover the child sender pack by structured binding"
clauses = ["exec.when.all", "exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
template <class Sender> int sum(Sender source) {
  auto [tag, data, ... children] = source;
  static_assert(sizeof...(children) == 3);
  auto [a, b, c] = *std::this_thread::sync_wait(when_all(children...));
  return a + b + c;
}
int main() { return sum(when_all(just(40), just(1), just(1))); }
