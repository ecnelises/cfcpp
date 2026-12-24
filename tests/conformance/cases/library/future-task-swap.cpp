/* cf-test
purpose = "Transfer the shared state and callable by swapping with an empty task."
clauses = ["futures.task", "futures.task.members", "futures.task.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <future>
#include <type_traits>
using Task = std::packaged_task<int(int)>;
int f(int n) { return n; }
static_assert(!std::is_copy_constructible_v<Task>);
static_assert(std::is_nothrow_move_constructible_v<Task>);
static_assert(std::is_nothrow_move_assignable_v<Task>);
static_assert(std::is_nothrow_default_constructible_v<Task>);
int main() {
  Task a(f), b;
  auto result = a.get_future();
  std::swap(a, b);
  b(42);
  return !a.valid() && b.valid() ? result.get() : 0;
}
