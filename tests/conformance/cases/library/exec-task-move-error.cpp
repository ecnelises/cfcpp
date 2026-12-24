/* cf-test
purpose = "Deliver a move-only custom task error"
clauses = ["task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>
#include <utility>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct Err {
  int n;
  Err(int v) : n(v) {}
  Err(Err &&e) : n(std::exchange(e.n, 0)) {}
};
struct E {
  using error_types = completion_signatures<set_error_t(Err)>;
};
task<int, E> f() {
  co_yield with_error{Err(42)};
  co_return 1;
}
int main() {
  auto r = sync_wait(f() | upon_error([](Err e) { return e.n; }));
  return std::get<0>(*r);
}
