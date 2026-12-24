/* cf-test
purpose = "Complete with an empty error set"
clauses = ["task.class", "task.promise"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct E {
  using error_types = completion_signatures<>;
};
task<int, E> f() { co_return 42; }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
