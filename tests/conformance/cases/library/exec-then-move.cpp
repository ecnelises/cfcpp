/* cf-test
purpose = "Transfer a move-only datum to the continuation"
clauses = ["exec.then"]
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
struct X {
  int n;
  X(int n) : n(n) {}
  X(const X &) = delete;
  X(X &&) = default;
};
int main() {
  auto s = just(X{42}) | then([](X a) { return a.n; });
  return std::get<0>(*sync_wait(std::move(s)));
}
