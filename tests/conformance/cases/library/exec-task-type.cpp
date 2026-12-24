/* cf-test
purpose = "Check task ownership and default error types"
clauses = ["task.class", "task.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <exception>
#include <execution>
#include <tuple>
#include <type_traits>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
static_assert(sender<task<int>> && !sender<task<int> &>);
static_assert(!std::is_default_constructible_v<task<int>> &&
              !std::is_copy_constructible_v<task<int>> &&
              std::is_nothrow_move_constructible_v<task<int>>);
static_assert(
    std::is_same_v<task<>::error_types,
                   completion_signatures<set_error_t(std::exception_ptr)>>);
task<int> f() { co_return 42; }
int main() {
  auto r = sync_wait(f());
  return r ? std::get<0>(*r) : 1;
}
