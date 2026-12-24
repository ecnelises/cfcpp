/* cf-test
purpose = "Move a noncopyable function through the pipe"
clauses = ["exec.then", "exec.adapt.obj"]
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
struct Fn {
  int n;
  Fn(int n) : n(n) {}
  Fn(const Fn &) = delete;
  Fn(Fn &&) = default;
  int operator()(int a) && noexcept { return a + n; }
};
int main() {
  auto op = then(Fn{2});
  static_assert(!std::copy_constructible<decltype(op)>);
  auto s = just(40) | std::move(op);
  return std::get<0>(*sync_wait(std::move(s)));
}
